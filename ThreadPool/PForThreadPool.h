// PForThreadPool.h

#ifndef PFOR_THREAD_POOL_H
#define PFOR_THREAD_POOL_H

#pragma once
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <future>
#include <atomic>
#include <deque>
#include <stdexcept>
#include <exception>
#include <memory>
#include <utility>


class PForThreadPool {
public:
    using RET = int; // not happy with void here
    using FUNC = std::function<RET()>;

private:
    struct queued_task {
        std::function<void()> fn;
        std::shared_ptr<std::promise<RET>> promise; // used to cancel pending tasks
    };

    std::vector<std::thread> workers;
    std::deque<queued_task> tasks;
    mutable std::mutex m;
    std::condition_variable c;
    std::atomic<bool> stopflag{ true }; // true == stopped

public:
    PForThreadPool() noexcept : stopflag(true) {}

    PForThreadPool(const PForThreadPool&) = delete;
    PForThreadPool(PForThreadPool&&) = delete;
    PForThreadPool& operator=(const PForThreadPool&) = delete;
    PForThreadPool& operator=(PForThreadPool&&) = delete;

    ~PForThreadPool() noexcept {
        try {
            stop();
        }
        catch (...) {}
    }

    void start(size_t num_threads) {
		bool expected = true; // if stopflag == true (stopped), then we can set the flag to false and start the threads
		if (!stopflag.compare_exchange_strong(expected, false)) // otherwise if stopflag == false (the threads are already running)...
            return; // do nothing

        if (num_threads == 0) {
            num_threads = std::thread::hardware_concurrency();
            if (num_threads == 0)
                num_threads = 2; // default to 2 threads
		}

        workers.reserve(num_threads);
        for (size_t i = 0; i < num_threads; ++i) {
            workers.emplace_back([this] {
                for (;;) {
                    queued_task qtask;
                    {
                        std::unique_lock<std::mutex> lck(m);

                        // Wait until there is a task or the pool is stopped
                        c.wait(lck,
                            [this]() noexcept -> bool { return stopflag.load() || !tasks.empty(); }
                        );

                        if (stopflag.load() && tasks.empty())
                            return;

                        qtask = std::move(tasks.front());
                        tasks.pop_front();
                    }
                    try {
                        qtask.fn();
                    }
                    catch (...) {
                        // exceptions inside task already forwarded to the promise by wrapper,
                        // but swallow here to avoid terminating the worker thread.
                    }
                }
                });
        }
    }

    // stop with option to discard pending tasks.
    // If discard_pending == true, queued tasks' futures will be set with an exception.
    void stop(bool discard_pending = false) {
        bool expected = false;
        if (!stopflag.compare_exchange_strong(expected, true))
            return; // already stopping/stopped

        {
            std::unique_lock<std::mutex> lck(m);
            if (discard_pending && !tasks.empty()) {
                // notify all pending promises that the task was cancelled
                for (auto& qt : tasks) {
                    if (qt.promise) {
                        try {
                            qt.promise->set_exception(std::make_exception_ptr(std::runtime_error("task cancelled")));
                        }
                        catch (...) {
                            // ignore if promise already satisfied
                        }
                    }
                }
                tasks.clear();
            }
            stopflag.store(true);
        }

        c.notify_all();

        for (std::thread& worker : workers) {
            if (worker.joinable()) {
                try {
                    worker.join();
                }
                catch (...) {
                    // ignore
                }
            }
        }
        workers.clear();
    }

    inline int number_of_threads() const noexcept {
        return static_cast<int>(workers.size());
    }

    inline bool is_running() const noexcept {
        return !stopflag.load();
    }

    std::pair<int, int> get_chunks_info(int start_index, int end_index_inclusive, int for_loop_step) const noexcept {
        const auto n_threads = number_of_threads();
        if (n_threads < 1)
			return { 0,0 }; // no threads
        if (start_index > end_index_inclusive || for_loop_step < 1)
            return { 0,0 }; // incorrect inputs - no chunks to process
        const int n_iterations = ((end_index_inclusive - start_index) / for_loop_step) + 1; // >0
        const int n_chunks = std::min<int>(n_iterations, n_threads); // >0
        const int chunk_iterations = (n_iterations + n_chunks - 1) / n_chunks;
        const int chunk_size = chunk_iterations * for_loop_step;
		return { n_chunks, chunk_size }; // returns <number_of_chunks, chunk_size> pair
    }

    void set_pfor_loop_chunks(int start_index, int end_index, int step, std::vector<int>& chunks) const {
		//TODO: just calculate step_size and last_step_size instead of storing all chunk boundaries

        chunks.clear();
        const auto n_threads = number_of_threads();

        // start_index <= end_index // inclusive [start_index,end_index], where (start_index <= end_index), so there will be at least one iteration
        // step >= 1                // always ascending
        // workers.size() >= 1      // at least one thread
        if (step < 1 || end_index < start_index || n_threads < 1) {
            chunks.clear(); // incorrect inputs - no chunks to process
            return;
        }

        // number of iterations of: for(i = start_index; i <= end_index; i += step)
        const auto n_iterations = ((end_index - start_index) / step) + 1;       // >0
        const auto n_chunks = std::min<int>(n_iterations, n_threads);           // >0
        const auto chunk_iterations = (n_iterations + n_chunks - 1) / n_chunks;
        const auto chunk_indices = chunk_iterations * step;
        const auto last_exclusive = end_index + 1;

        std::vector<int> _chunks;
        _chunks.reserve(n_chunks + 1);
        auto chunk_start = start_index;
        _chunks.emplace_back(chunk_start);
        for (int i = 0; i < n_chunks; ++i) {
            const auto chunk_end = chunk_start + chunk_indices; // exclusive

            if (chunk_end < last_exclusive) {
                _chunks.emplace_back(static_cast<int>(chunk_end));
            }
            else {
                _chunks.emplace_back(static_cast<int>(last_exclusive));
                break;
            }

            chunk_start = chunk_end; // prepare for the next chunk
        }
        chunks.swap(_chunks);
    }

    // Submit a task. The function returns a std::future containing the result.
    std::future<RET> submit(FUNC&& f)
    {
        auto promise = std::make_shared<std::promise<RET>>();
        std::future<RET> res = promise->get_future();

        // wrapper that runs the user function and sets the promise
        std::function<void()> wrapper = [p = promise, func = std::move(f)]() mutable {
            try {
                RET const value = func();
                p->set_value(value);
            }
            catch (...) {
                try {
                    p->set_exception(std::current_exception());
                }
                catch (...) {}
            }
            };

        {
            std::unique_lock<std::mutex> lock(m);
            if (stopflag.load())
                throw std::runtime_error("submit on stopped PForThreadPool");
            tasks.emplace_back(queued_task{ std::move(wrapper), promise });
        }

        c.notify_one();
        return res;
    }

    // Submit multiple tasks. Results are stored in the provided vector of futures.
    void submit_all(std::vector<FUNC>&& vf, std::vector<std::future<RET>>& results)
    {
        const size_t n_tasks = vf.size();

        results.clear();
        results.reserve(n_tasks);

        std::vector<std::shared_ptr<std::promise<RET>>> promises;
        promises.reserve(n_tasks);

        std::vector<std::function<void()>> wrappers;
        wrappers.reserve(n_tasks);

        for (auto& f : vf) {
            promises.emplace_back(std::make_shared<std::promise<RET>>());
            auto& promise = promises.back();
            results.emplace_back(promises.back()->get_future());

            // wrapper that runs the user function and sets the promise
            std::function<void()> wrapper = [p = promise, func = std::move(f)]() mutable {
                try {
                    RET const value = func();
                    p->set_value(value);
                }
                catch (...) {
                    try {
                        p->set_exception(std::current_exception());
                    }
                    catch (...) {}
                }
                };

            wrappers.emplace_back(std::move(wrapper));
        }

        {
            std::unique_lock<std::mutex> lock(m);
            if (stopflag.load()) // check once
                throw std::runtime_error("submit_all on stopped PForThreadPool");

            for (size_t i = 0; i < n_tasks; ++i) {
                tasks.emplace_back(queued_task{ std::move(wrappers[i]), promises[i] });
            }
        }

        c.notify_all();

    } // end of submit_all

};

#endif // PFOR_THREAD_POOL_H
