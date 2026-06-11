// ThreadSafeQueue.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "thread_safe_queue1.h"
#include <thread>
#include "../stopwatch/stopwatch.h"

const int N = 200;
thread_safe_queue<int> q;
int v[N];

void producer_func(int k, thread_safe_queue<int>* q) {
    int ms = 10; // static_cast<int>((rand() * 100.0) / RAND_MAX);
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
    q->put(k);
}

void consumer_func(int* v, thread_safe_queue<int>* q) {
    int ms = 10; // static_cast<int>((rand() * 100.0) / RAND_MAX);
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
    while (true) {
        int k;
        if (q->get(k, std::chrono::milliseconds(30))) {
            v[k] = k+1;
            return;
        }
    }
}

void test() {

    // 1 producer and 1 consumer (no threads)
    {
        v[33] = 0;

        producer_func(33, &q);
        consumer_func(v, &q);

        if (v[33] != 34)
            std::cout << "Error\n";
    }

    // 1 producer and 1 consumer (2 threads)
    {
        v[33] = 0;

        std::thread a(producer_func, 33, &q);
        std::thread b(consumer_func, v, &q);

        b.join();

        if (v[33] != 34)
            std::cout << "Error\n";
    }

    // N producers and N consumers (multiple threads)
    std::vector<std::thread> threads;
    for (int i = 0; i < N; ++i) {
        threads.push_back(std::thread(producer_func, i, &q));
        threads.push_back(std::thread(consumer_func, v, &q));
    }

    for (int i = 0; i < N*2; ++i) {
        threads[i].join();
    }

    // check results
    bool OK = true;
    for (int i = 0; i < N; ++i) {
        if (v[i] != i + 1) {
            std::cout << "Error: " << "v[" << i << "] = " << v[i] << "\n";
            OK = false;
            break;
        }
    }
    if (OK)
        std::cout << "Success\n";
    else
        std::cout << "Failure\n";

    //std::cout << "End of test\n";
}


int main()
{
//    producer_func(100, &q);

    std::cout << "thread_safe_queue test\n";
    test();
    microbenchmarking::stopwatch<> sw;
    test();
    auto t1 = sw.elapsed();

    std::cout << "took " << std::chrono::duration_cast<std::chrono::microseconds>(t1).count() << " ms\n";
}
