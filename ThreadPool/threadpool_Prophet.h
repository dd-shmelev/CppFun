#pragma once
#include <mutex>
#include <queue>
#include <list>
#include <future>
#include <iostream>
#include <cassert>

//#pragma once
#include <queue>
#include <list>
#include <mutex>
#include <condition_variable>

template <class _Ty, class _Container = std::queue<_Ty, std::list<_Ty>>>
class thread_safe_queue {
	mutable std::mutex m;
	std::condition_variable c;
	_Container q;

public:
	using value_type = typename _Container::value_type;
	//using reference = typename _Container::reference;
	//using const_reference = typename _Container::const_reference;
	//using size_type = typename _Container::size_type;
	//using container_type = _Container;

	static_assert(std::is_same_v<_Ty, value_type>,
		"thread_safe_queue template parameters have inconsistent types");

	thread_safe_queue() noexcept {}
	//virtual ~thread_safe_queue() noexcept {}

	// Test whether the queue is empty
	bool empty() const noexcept(noexcept(q.empty())) {
		return q.empty();
	}

	// Put element at the back of the queue
	void put(const _Ty& elem) {
		{
			std::lock_guard<decltype(m)> lck(m);
			q.push(elem);
		}
		c.notify_one();
	}

	// Put (move) element at the back of the queue
	void put(_Ty&& elem) {
		{
			std::lock_guard<decltype(m)> lck(m);
			q.push(std::move(elem));
		}
		c.notify_one();
	}

	// Try to get the first element without waiting.
	// Return true on success and false otherwise
	bool get(_Ty& elem) {
		return get(elem, std::chrono::seconds(0));
	}

	// Try to get the first element, wait for the specified period of time,
	// if the queue is empty. Return true on success and false otherwise
	template<class Rep, class Period>
	bool get(_Ty& elem, const std::chrono::duration<Rep, Period>& period) {
		std::unique_lock<decltype(m)> lck(m);
		if (c.wait_for(lck, period, [this]()->bool { return !q.empty(); })) {
			elem = std::move(q.front());
			q.pop();
			return true;
		}
		return false;
	}
};

class thread_pool_worker_base;

class thread_pool_base {
	friend class thread_pool_worker_base;
protected:
	virtual void release(thread_pool_worker_base& w) = 0;
public:
	thread_pool_base() noexcept {}
	thread_pool_base(const thread_pool_base&) = delete;
	thread_pool_base(thread_pool_base&&) = delete;
	thread_pool_base& operator=(const thread_pool_base&) = delete;
	thread_pool_base& operator=(thread_pool_base&&) = delete;
	virtual ~thread_pool_base() noexcept {}
};

class thread_pool_worker_base {
protected:
	std::mutex mtx;
	std::condition_variable cond;
	thread_pool_base* parent_thread_pool;
	size_t index_in_the_pool;
	std::thread* thread;

	void release() {
		if (parent_thread_pool)
			parent_thread_pool->release(*this);
	}

public:
	thread_pool_worker_base() noexcept : parent_thread_pool(nullptr),
		index_in_the_pool(0), thread(nullptr) {}
	thread_pool_worker_base& operator=(const thread_pool_worker_base&) = delete;
	thread_pool_worker_base& operator=(thread_pool_worker_base&&) = delete;
	virtual ~thread_pool_worker_base() noexcept {}

	size_t get_index_in_the_pool() const noexcept {
		return index_in_the_pool;
	}

	void init(thread_pool_base* pool, size_t i) noexcept {
		//assert(parent_thread_pool == nullptr && thread == nullptr);
		parent_thread_pool = pool;
		index_in_the_pool = i;
	}

};

template<class FUNC>
class thread_pool_worker : public thread_pool_worker_base {
	std::packaged_task<FUNC>* task;
	std::list<std::packaged_task<FUNC>*> tasks;

	static std::packaged_task<FUNC>* end() noexcept {
		static std::packaged_task<FUNC> end;
		return &end;
	}

	static void worker_func(thread_pool_worker* w) {
		if (!w)
			return;
		std::unique_lock<std::mutex> lock(w->mtx);
		if (w->task == nullptr)
			w->release();
		for (;;) {
			if (w->task == nullptr)
				w->cond.wait(lock, [=]()noexcept->bool  {
				return (w->task != nullptr); });
			if (w->task == end())
				break;
			(*w->task)();
			for (auto tsk : w->tasks)
				if (tsk)
					(*tsk)();
			w->task = nullptr;
			w->tasks.clear();
			w->release();
		}
		w->task = nullptr;
	}

public:
	thread_pool_worker() noexcept : task(nullptr) {}
	thread_pool_worker(const thread_pool_worker&) = delete;
	thread_pool_worker(thread_pool_worker&&) = delete;
	thread_pool_worker& operator=(const thread_pool_worker&) = delete;
	thread_pool_worker& operator=(thread_pool_worker&&) = delete;
	~thread_pool_worker() noexcept {
		try {
			stop();
		}
		catch (...) {
			//std::cerr << "thread_pool_worker error" << std::endl;
		}
	}

	void start() {
		std::lock_guard<std::mutex> lock(mtx);
		if (!thread)
			thread = new std::thread(worker_func, this);
	}

	void stop() {
		{
			// wait for the current task to complete (if any)
			std::lock_guard<std::mutex> lock(mtx);
			task = end(); // assign end-task
		}
		cond.notify_one();
		std::this_thread::yield();
		if (thread && thread->joinable())
			thread->join();
		delete thread;
		thread = nullptr;
	}

	void assign(std::packaged_task<FUNC>& tsk) {
		assert(this->task == nullptr);
		{
			std::lock_guard<std::mutex> lock(mtx);
			this->task = &tsk;
		}
		cond.notify_one();
	}

	void assign(std::list<std::packaged_task<FUNC>*>& tsks) {
		assert(this->task == nullptr);
		{
			std::lock_guard<std::mutex> lock(mtx);
			this->task = tsks.front();
			tsks.pop_front();
			this->tasks = tsks;
		}
		cond.notify_one();
	}

};


//template<typename RET = void>
class module_thread_pool : public thread_pool_base {
public:
	using RET = int;
	using TASK = std::packaged_task<RET(void)>;
	using RESULT = std::future<RET>;

private:
	std::vector<thread_pool_worker<RET(void)>> workers;
	thread_safe_queue<size_t> free_workers;
	size_t current_size;

protected:
	void release(thread_pool_worker_base& w) override {
		free_workers.put(w.get_index_in_the_pool());
	}

public:
	module_thread_pool(size_t sz) : workers(sz), current_size(0) {
		//start();
	}
	module_thread_pool(const module_thread_pool&) = delete;
	module_thread_pool(module_thread_pool&&) = delete;
	module_thread_pool& operator=(const module_thread_pool&) = delete;
	module_thread_pool& operator=(module_thread_pool&&) = delete;
	~module_thread_pool() noexcept {
		stop();
	}

	void start(size_t sz) {
		if (current_size > 0)
			return; // need to call stop before restarting
		current_size = (sz > capacity()) ? capacity() : sz;
		for (size_t i = 0; i < current_size; ++i) {
			auto& w = workers.at(i);
			w.init(this, i);
			w.start();
			release(w);
		}
	}

	void stop() {
		for (size_t i = 0; i < current_size; ++i) {
			workers.at(i).stop();
		}
		current_size = 0;
	}

	virtual bool run(TASK& task) {
		size_t i = 0;
		if (free_workers.get(i)) {
			workers.at(i).assign(task);
			return true;
		}
		return false;
	}

	virtual bool run(std::list<TASK*>& tasks) {
		size_t i = 0;
		if (free_workers.get(i)) {
			workers.at(i).assign(tasks);
			return true;
		}
		return false;
	}

	size_t capacity() const noexcept { return workers.size(); }

	size_t size() const noexcept { return current_size; }
};
