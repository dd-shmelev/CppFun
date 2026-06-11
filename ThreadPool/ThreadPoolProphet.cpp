// ThreadPool.cpp : Defines the entry point for the console application.
//

#include "targetver.h"

#include "threadpool_Prophet.h"

#include <iostream>

int f1() {
	return 1;
}

int test_Prophet()
{
	//Prophet:
	{
		module_thread_pool pool(5);
		pool.start(3);
		std::packaged_task<int()> t1(f1);
		auto res1 = t1.get_future();
		pool.run(t1);
		std::cout << "res1 = " << res1.get() << '\n';
		pool.stop();
	}

	return 0;
}

