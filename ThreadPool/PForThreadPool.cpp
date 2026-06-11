// PForThreadPool.cpp


#include "PForThreadPool.h"

#include <vector>
#include <thread>
#include <future>

#include <iostream>
#include <sstream>
#include <cassert>

#include "..\Stopwatch\stopwatch.h"




class CalcResData {
public:
    int lv_I;
    std::vector<double> lv_RESULT;
    int m_t = 0;

    int test();

} calcResData;


int CalcResData::test() {

    unsigned int n_threads = 2 * std::thread::hardware_concurrency();
    std::cout << n_threads << " concurrent threads.\n";
    if (n_threads == 0)
        n_threads = 4;


    // Create a pool
    //static thread_local
    PForThreadPool pool;

    pool.start(n_threads);

    std::vector<std::future<int>> results;

    int start_index = 1;
    int end_index = 3500000;
    int step = 1;

    
    std::vector<int> chunks; // [start_index, start_index+chunk_size)
    chunks.reserve(pool.number_of_threads());
    pool.set_pfor_loop_chunks(start_index, end_index, step, chunks);


    lv_I = 1;
    lv_RESULT.resize(end_index + 1, 0.0);
    m_t = 0;
    
    
    // PARALLEL EXECUTION ----------------------------------------------------------------------

    microbenchmarking::stopwatch<> sw2;

    // CHUNKS LOOP ----------------------------------------------------------------------
    auto _start_index = chunks[0];
    for (int i = 1; i < chunks.size(); ++i) {
        auto const _end_index = chunks[i];
        results.emplace_back(
            pool.submit(
                [_start_index, _end_index, step, this]() -> int {

                    // DECLARATIONS -------------------------------------------------------------------
                    double* pRESULT_I = lv_RESULT.data() + _start_index;
                    // LOOP VAR -----------------------------------------------------------------------
                    int tempFirstVal = int(_start_index);
                    int lv_I = tempFirstVal;
                    // LOOP HEADER --------------------------------------------------------------------
                    for (; lv_I < _end_index; lv_I += step, pRESULT_I += step)
                    {
                        // LOOP BODY ------------------------------------------------------------------
                        *pRESULT_I = ((sin(lv_I) + cos(lv_I)) + exp((((double)(lv_I) * 0.1))));
                        //BreakLoop();
                        // BREAK LOOP? ----------------------------------------------------------------
                    }
					return _end_index;

            }
            ));
		_start_index = _end_index;
    }

    // Wait for all results and print them. Check for exceptions as some of the tasks might have failed!
    int n_failed = 0;
    for (auto& result : results) {
        try {
            result.get();
        }
        catch (const std::exception&) {
            ++n_failed;
            continue;
        }
    }

    auto t2 = sw2.elapsed();
    std::cout << "time2: " << std::chrono::duration_cast<std::chrono::microseconds>(t2).count() << " mcs\n";

    if (n_failed > 0) {
        std::cout << n_failed << " tasks failed." << std::endl;
    }

    std::cout << lv_RESULT[500] << ", " << lv_RESULT[501] << std::endl;

    return 0;
}

// --- Example Usage ---
int test_pfor_pool1() {

//    calcResData.test();


    unsigned int n_threads = std::thread::hardware_concurrency();
    std::cout << n_threads << " concurrent threads are supported.\n";


    // Create a pool
    static thread_local
    PForThreadPool pool;

    pool.start(n_threads); 
    
    std::vector<std::future<int>> results;

    int start_index = 1;
    int end_index = 3500000;
    int step = 1;

    std::vector<int> chunks; // [start_index, start_index+chunk_size)

    {
        chunks.clear();
        chunks.reserve(n_threads);
        //
        //pool.set_pfor_loop_chunks(1, 1, 1, 1, chunks);
		pool.set_pfor_loop_chunks(1, 1, 1, chunks);
        // +[0]	(1, 2)	std::pair<int,int>

        chunks.clear();
        chunks.reserve(n_threads);
        pool.set_pfor_loop_chunks(10, 15, 2, chunks);
        //+[0](10, 12)	std::pair<int, int>
        //+[1](12, 14)	std::pair<int, int>
        //+[2](14, 16)	std::pair<int, int>

        chunks.clear();
        chunks.reserve(n_threads);
        pool.set_pfor_loop_chunks(0, 100, 33, chunks);
        //+[0](0, 33)	std::pair<int, int>
        //+[1](33, 66)	std::pair<int, int>
        //+[2](66, 99)	std::pair<int, int>
        //+[3](99, 101)	std::pair<int, int>

        chunks.clear();
        chunks.reserve(n_threads);
        pool.set_pfor_loop_chunks(0, 100, 7, chunks);
        //+[0](0, 21)	std::pair<int, int>
        //+[1](21, 42)	std::pair<int, int>
        //+[2](42, 63)	std::pair<int, int>
        //+[3](63, 84)	std::pair<int, int>
        //+[4](84, 101)	std::pair<int, int>

        chunks.clear();
        chunks.reserve(n_threads);
        pool.set_pfor_loop_chunks(0, 100, 4, chunks);
        /*
+		[0]	(0, 16)	std::pair<int,int>
+		[1]	(16, 32)	std::pair<int,int>
+		[2]	(32, 48)	std::pair<int,int>
+		[3]	(48, 64)	std::pair<int,int>
+		[4]	(64, 80)	std::pair<int,int>
+		[5]	(80, 96)	std::pair<int,int>
+		[6]	(96, 101)	std::pair<int,int>
        */

        chunks.clear();
        chunks.reserve(n_threads);
        pool.set_pfor_loop_chunks(0, 100, 3, chunks);
        /*
+		[0]	(0, 15)	std::pair<int,int>
+		[1]	(15, 30)	std::pair<int,int>
+		[2]	(30, 45)	std::pair<int,int>
+		[3]	(45, 60)	std::pair<int,int>
+		[4]	(60, 75)	std::pair<int,int>
+		[5]	(75, 90)	std::pair<int,int>
+		[6]	(90, 101)	std::pair<int,int>
        */

        chunks.clear();
        chunks.reserve(n_threads);
        pool.set_pfor_loop_chunks(0, 100, 3, chunks);
        /*
+		[0]	(0, 12)	std::pair<int,int>
+		[1]	(12, 24)	std::pair<int,int>
+		[2]	(24, 36)	std::pair<int,int>
+		[3]	(36, 48)	std::pair<int,int>
+		[4]	(48, 60)	std::pair<int,int>
+		[5]	(60, 72)	std::pair<int,int>
+		[6]	(72, 84)	std::pair<int,int>
+		[7]	(84, 96)	std::pair<int,int>
+		[8]	(96, 101)	std::pair<int,int>
        */

        chunks.clear();
        chunks.reserve(n_threads);
        pool.set_pfor_loop_chunks(0, 10, 3, chunks);
        /*
+		[0]	(0, 3)	std::pair<int,int>
+		[1]	(3, 6)	std::pair<int,int>
+		[2]	(6, 9)	std::pair<int,int>
+		[3]	(9, 11)	std::pair<int,int>
        */

        chunks.clear();
        chunks.reserve(n_threads);
        pool.set_pfor_loop_chunks(2, 10, 3, chunks); // 2, 5, 8
        /*
+		[0]	(2, 5)	std::pair<int,int>
+		[1]	(5, 8)	std::pair<int,int>
+		[2]	(8, 11)	std::pair<int,int>
        */

        chunks.clear();

    }

    microbenchmarking::stopwatch<> sw0;

	// inputs: [start_index, <= end_index], step>0, n_threads>0
    chunks.clear();
    chunks.reserve(n_threads);
    pool.set_pfor_loop_chunks(start_index, end_index, step, chunks);

    auto t0 = sw0.elapsed();
    std::cout << "time0: " << std::chrono::duration_cast<std::chrono::nanoseconds>(t0).count() << " ms\n";

    int lv_I = 1;
	std::vector<double> lv_RESULT(end_index + 1, 0.0);
    int m_t = 0;
    
    microbenchmarking::stopwatch<> sw1;

    auto c_XF_evaluate = [start_index, end_index, step, &lv_I, &lv_RESULT](int t, int loop) -> int
        {
            int m_t = t; // set local m_t
            //BEGIN_EXT_(v_XF)
            { //begin FOR-loop lv_I
                {
                    double* pRESULT_I = lv_RESULT.data() + start_index;
                    int tempFirstVal = int(start_index);
                    int lv_I = tempFirstVal;
                    for (; lv_I <= end_index; lv_I += step, pRESULT_I += step)
                    {
                        *pRESULT_I = ((sin(lv_I) + cos(lv_I)) + exp((((double)(lv_I) * 0.1))));
                        //BreakLoop();
                    }
                    //this->lv_I = lv_I;	// Store updated loop variable in EF
                }
            } //end FOR-loop lv_I;
            //END_EXT_(v_XF)
            return lv_I;
        }
        ; // end of c_XF::_evaluate

	c_XF_evaluate(0, 0);

    auto t1 = sw1.elapsed();
    std::cout << "time1: " << std::chrono::duration_cast<std::chrono::microseconds>(t1).count() << " microseconds\n";

    std::cout << lv_RESULT[500] << ", " << lv_RESULT[501] << std::endl;

    std::vector<double> lv_RESULT_0(end_index + 1, 0.0);
    lv_RESULT_0.swap(lv_RESULT);

	// PARALLEL EXECUTION ----------------------------------------------------------------------

	microbenchmarking::stopwatch<> sw2;

    auto _start_index = chunks[0];
    for (int i = 1; i < chunks.size(); ++i) {
		auto const _end_index = chunks[i];
        results.emplace_back(
            pool.submit(
                [_start_index, _end_index, step, &lv_RESULT]() -> int {


                    // DECLARATIONS -----------------------------------------------------------------------
                    double* pRESULT_I = lv_RESULT.data() + _start_index;
                    // LOOP VAR -----------------------------------------------------------------------
                    int tempFirstVal = int(_start_index);
                    int lv_I = tempFirstVal;
                    // LOOP HEADER -----------------------------------------------------------------------
                    for (; lv_I < _end_index; lv_I += step, pRESULT_I += step)
                    {
                        // LOOP BODY -----------------------------------------------------------------------
                        *pRESULT_I = ((sin(lv_I) + cos(lv_I)) + exp((((double)(lv_I) * 0.1))));
                        //BreakLoop();
// BREAK LOOP? -----------------------------------------------------------------------
                    }

/*
                    // DECLARATIONS -----------------------------------------------------------------------
                    double* pRESULT_I = lv_RESULT.data() + _start_index;
                    // LOOP VAR -----------------------------------------------------------------------
                    const int tempFirstVal = int(_start_index);
                    int lv_I = tempFirstVal;

                    const int chunk_size = (_end_index - _start_index) / step;
                    constexpr int unroll_factor = 4;
                    const bool use_unrolled_for_loop = (chunk_size > unroll_factor) ? true : false;

                    // we use unrolled loop with factor 4, if chunk_size >= 8
                    // e.g., chunk_size = 23, unroll_factor = 4, we use for-loop with 5 unrolled iterations + for-loop (without unrolling) for the remaining 3 iterations
                    // so we always generate 2 for-loops: one unrolled, one normal

                    int n_iterations = chunk_size / unroll_factor;
                    int remainder = chunk_size % unroll_factor;

                    // unrolled:
                    if (use_unrolled_for_loop)
                    {
                        for (int _i = 0; _i < n_iterations; ++_i)
                        {
                            *pRESULT_I = ((sin(lv_I) + cos(lv_I)) + exp((((double)(lv_I) * 0.1))));
                            lv_I += step;
                            pRESULT_I += step;

                            *pRESULT_I = ((sin(lv_I) + cos(lv_I)) + exp((((double)(lv_I) * 0.1))));
                            lv_I += step;
                            pRESULT_I += step;

                            *pRESULT_I = ((sin(lv_I) + cos(lv_I)) + exp((((double)(lv_I) * 0.1))));
                            lv_I += step;
                            pRESULT_I += step;

                            *pRESULT_I = ((sin(lv_I) + cos(lv_I)) + exp((((double)(lv_I) * 0.1))));
                            lv_I += step;
                            pRESULT_I += step;
                        }
                    }

                    // normal:
                    for (int _r = 0; _r < remainder; ++_r)
                    {
                        *pRESULT_I = ((sin(lv_I) + cos(lv_I)) + exp((((double)(lv_I) * 0.1))));
                        lv_I += step;
                        pRESULT_I += step;
                    }
*/
                    return _end_index;
                }
            ));
		_start_index = _end_index;
    }

    pool.start(n_threads);

	// Wait for all results and print them. Check for exceptions as some of the tasks might have failed!
	int n_failed = 0;
    for (auto& result : results) {
        try {
            result.get();
        }
        catch (const std::exception&) {
            ++n_failed;
            continue;
        }
    }

    auto t2 = sw2.elapsed();
    std::cout << "time2: " << std::chrono::duration_cast<std::chrono::microseconds>(t2).count() << " microseconds\n";

    if (n_failed > 0) {
        std::cout << n_failed << " tasks failed." << std::endl;
	}

	std::cout << lv_RESULT[500] << ", " << lv_RESULT[501] << std::endl;

    for (int i = 0; i < lv_RESULT.size(); ++i) {
        if (lv_RESULT[i] != lv_RESULT_0[i]) {
            std::cout << "Error: " << i << " " << lv_RESULT[i] << " != " << lv_RESULT_0[i] << std::endl;
            break;
        }
    }

    lv_RESULT.clear();
    results.clear();

    pool.stop(true);

    return 0;
}

int test_pfor_pool2() {

    PForThreadPool pool;

    pool.start(3);

    std::vector<std::future<int>> results;

    int start_index = 1;
    int end_index = 3500000;
    int step = 1;

    std::vector<int> chunks; // [start_index, start_index+chunk_size)

    pool.set_pfor_loop_chunks(10, 15, 2, chunks);
    //+[0](10, 12)	std::pair<int, int>
    //+[1](12, 14)	std::pair<int, int>
    //+[2](14, 16)	std::pair<int, int>

    auto _start_index = chunks[0];
    for (size_t i = 1; i < chunks.size(); ++i) {
        auto const _end_index = chunks[i];
        results.emplace_back(
            pool.submit(
                [_start_index, _end_index, step]() -> int {
                    std::cout << _start_index << '.' << _end_index << '.' << step << std::endl;
                    return _end_index;
                }
            ));
        _start_index = _end_index;
	}

    int n_failed = 0;
    for (auto& result : results) {
        try {
            result.get();
        }
        catch (const std::exception&) {
            ++n_failed;
            continue;
        }
    }

    if (n_failed > 0) {
        std::cout << n_failed << " tasks failed." << std::endl;
    }

    return 0;
}


int test_pfor_pool3() {

    std::cout << "begin PForThreadPool test3\n" ;

    PForThreadPool pool;
    pool.start(15);

    const int start_index = 1;
    const int end_index = 3500000;
    const int step = 1;

    std::vector<int> chunks; // [start_index, start_index+chunk_size, ...)
    pool.set_pfor_loop_chunks(start_index, end_index, step, chunks);

    if (chunks.size() > 1) {
        std::vector<PForThreadPool::FUNC> funcs;

        auto _start_index = chunks[0];
        for (size_t i = 1; i < chunks.size(); ++i) {
            auto const _end_index = chunks[i];
            funcs.push_back(
                [_start_index, _end_index, step]() -> int {
                    std::ostringstream oss;
                    oss << _start_index << '.' << _end_index << '.' << step << std::endl;
                    std::cout << oss.str();
                    return _end_index;
                }
            );
            _start_index = _end_index;
        }

        std::vector<std::future<PForThreadPool::RET>> results;

        // submit all tasks at once and return vector of futures
        pool.submit_all(std::move(funcs), results);

        // wait for submitted tasks to complete and check results
        int n_failed = 0;
        for (auto& result : results) {
            try {
                result.get();
            }
            catch (const std::exception&) {
                ++n_failed;
                continue;
            }
        }

        if (n_failed > 0) {
            std::cout << n_failed << " tasks failed." << std::endl;
        }
    }
    else {
        std::cout << "No tasks to process." << std::endl;
    }

    std::cout << "end PForThreadPool test3\n";

    return 0;
}


int test_pfor_pool4() {

    std::cout << "begin PForThreadPool test4\n";

    PForThreadPool pool;
    pool.start(3);

    const int start_index = 0;
    const int end_index = 27; // inclusive
    const int step = 2; // 1-3], 4-6], 7-9], 10-10], // 2 threads: 1-7) and 7-10+1)

    const std::pair<int,int> chunks_info = pool.get_chunks_info(start_index, end_index, step);
    const int n_chunks = chunks_info.first;
    const int chunk_size = chunks_info.second;
    if (n_chunks <= 0 || chunk_size <= 0) {
        std::cout << "No chunks to process or invalid chunk size\n";
        return 1;
    }

    std::vector<PForThreadPool::FUNC> funcs;
	funcs.reserve(n_chunks);

    //const int last_exclusive = end_index + 1;
    int const last_exclusive = end_index + 1;
    int chunk_end = last_exclusive;
    for (int chunk_start = start_index; chunk_start <= end_index; chunk_start = chunk_end)
    {
        chunk_end = chunk_start + chunk_size; // exclusive
        if (chunk_end > last_exclusive)
            chunk_end = last_exclusive;
        funcs.emplace_back(
            [chunk_start, chunk_end, step]() -> int {
                /////////////////////////////////
                std::ostringstream oss;
                oss << '[' << chunk_start << ':' << chunk_end << ')' << step << std::endl;
                std::cout << oss.str();
				/////////////////////////////////
                return chunk_end;
            }
        );
    }

    if (funcs.empty()) {
        std::cout << "No tasks to process." << std::endl;
        return 1;
    }

    std::vector<std::future<PForThreadPool::RET>> results;
	//results.reserve(funcs.size()); // no need to reserve -- will be reserved in submit_all()

    // submit all tasks at once and return vector of futures
    pool.submit_all(std::move(funcs), results);

    // wait for submitted tasks to complete and check results
    int n_failed = 0;
    for (auto& result : results) {
        try {
            result.get();
        }
        catch (const std::exception&) {
            ++n_failed;
            continue;
        }
    }

    if (n_failed > 0) {
        std::cout << n_failed << " tasks failed." << std::endl;
    }

    std::cout << "end PForThreadPool test4\n";

    return 0;
}

// GENERATED CODE EGAMPLE
/*
int example() {

    int _start_index = 0, _end_index = 23, step = 1;
    int lv_I = 0;
    std::vector<double> lv_RESULT;
	lv_RESULT.resize(24, 0.0);

    //[_start_index, _end_index, step, this]() -> int {

    // DECLARATIONS -----------------------------------------------------------------------
    double* pRESULT_I = lv_RESULT.data() + _start_index;


    // UNROLL? -----------------------------------------------------------------------
    int chunk_size = (_end_index - _start_index) / step;
    constexpr int unroll_factor = 4;
    const bool use_unrolled_for_loop = (chunk_size > unroll_factor) ? true : false;

	// we use unrolled loop with factor 4, if chunk_size >= 8
	// e.g., chunk_size = 23, unroll_factor = 4, we use for-loop with 5 unrolled iterations + for-loop (without unrolling) for the remaining 3 iterations
	// so we always generate 2 for-loops: one unrolled, one normal

    int n_iterations = chunk_size / unroll_factor;
    int remainder = chunk_size % unroll_factor;

    // unrolled:
    if (use_unrolled_for_loop)
    {
        for (int _i = 0; _i < n_iterations; ++_i)
        {
            *pRESULT_I = ((sin(lv_I) + cos(lv_I)) + exp((((double)(lv_I) * 0.1))));
            lv_I += step;
            pRESULT_I += step;

            *pRESULT_I = ((sin(lv_I) + cos(lv_I)) + exp((((double)(lv_I) * 0.1))));
            lv_I += step;
            pRESULT_I += step;

            *pRESULT_I = ((sin(lv_I) + cos(lv_I)) + exp((((double)(lv_I) * 0.1))));
            lv_I += step;
            pRESULT_I += step;

            *pRESULT_I = ((sin(lv_I) + cos(lv_I)) + exp((((double)(lv_I) * 0.1))));
            lv_I += step;
            pRESULT_I += step;
        }
    }

	// normal:
    for (int _r = 0; _r < remainder; ++_r)
    {
        *pRESULT_I = ((sin(lv_I) + cos(lv_I)) + exp((((double)(lv_I) * 0.1))));
        lv_I += step;
        pRESULT_I += step;
	}


    // LOOP VAR -----------------------------------------------------------------------
    int tempFirstVal = int(_start_index);
    int lv_I = tempFirstVal;

    if (unroll_factor > 1 && generate_for_loop) {
        // UNROLLED LOOP BODY -----------------------------------------------------------------------
        int n_iterations = (_end_index - _start_index) / (step * unroll_factor);
        int remainder = (_end_index - _start_index) % (step * unroll_factor);
        for (int iter = 0; iter < n_iterations; ++iter) {
            // Unrolled iterations
            for (int u = 0; u < unroll_factor; ++u) {
                *pRESULT_I = ((sin(lv_I) + cos(lv_I)) + exp((((double)(lv_I) * 0.1))));
                lv_I += step;
                pRESULT_I += step;
            }
        }
        // Handle remainder
        for (int r = 0; r < remainder / step; ++r) {
            *pRESULT_I = ((sin(lv_I) + cos(lv_I)) + exp((((double)(lv_I) * 0.1))));
            lv_I += step;
            pRESULT_I += step;
        }
    }
    // LOOP HEADER -----------------------------------------------------------------------
    for (; lv_I < _end_index; lv_I += step, pRESULT_I += step)
    {
        // LOOP BODY -----------------------------------------------------------------------
        *pRESULT_I = ((sin(lv_I) + cos(lv_I)) + exp((((double)(lv_I) * 0.1))));
        //BreakLoop();

    // BREAK LOOP? -----------------------------------------------------------------------
    }

return _end_index;
}
*/
