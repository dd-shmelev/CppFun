// ScopedAtomicLock.cpp
//

#include <iostream>
#include <thread>         // std::this_thread::sleep_for
#include <chrono>         // std::chrono::seconds
#include <vector>
#include <mutex>
#include "scoped_atomic_lock.h"


class Object {

private:
	scoped_atomic_lock::barrier m_Barrier;
	std::mutex m_Mutex;
	//std::string m_Str;
	std::atomic<bool> m_IsLocked;

	std::unique_ptr<scoped_atomic_lock> GetLock() {
		//Usage:
		//{
		//	auto lock { GetLock() }; 
		//	auto& folders = m_FoldersToIgnoreOnce;
		//	...
		//}
		std::unique_ptr<scoped_atomic_lock> p{ new scoped_atomic_lock{ m_Barrier } };
		return std::move(p);
	}

public:
	Object() {}
	~Object() {}

	void access() {
		auto lock{ GetLock() };
		if (m_IsLocked)
			std::cout << "Error 1\n";
		//std::this_thread::sleep_for(std::chrono::microseconds(2));
		m_IsLocked = true;
		std::cout << ".";
		if (!m_IsLocked)
			std::cout << "Error 2\n";
		std::this_thread::sleep_for(std::chrono::microseconds(2));
		m_IsLocked = false;
		if (m_IsLocked)
			std::cout << "Error 3\n";
	}

	void access2() {
		std::lock_guard<std::mutex> lock(m_Mutex);
		if (m_IsLocked)
			std::cout << "Error 1\n";
		//std::this_thread::sleep_for(std::chrono::microseconds(2));
		m_IsLocked = true;
		std::cout << ".";
		if (!m_IsLocked)
			std::cout << "Error 2\n";
		std::this_thread::sleep_for(std::chrono::microseconds(2));
		m_IsLocked = false;
		if (m_IsLocked)
			std::cout << "Error 3\n";
	}

} obj;

void func(Object* obj) {
	//int ms = 2; // static_cast<int>((rand() * 100.0) / RAND_MAX);
	//std::this_thread::sleep_for(std::chrono::microseconds(2));
	obj->access();
}

void func2(Object* obj) {
	//int ms = 2; // static_cast<int>((rand() * 100.0) / RAND_MAX);
	//std::this_thread::sleep_for(std::chrono::microseconds(2));
	obj->access2();
}

void test() {
	//std::thread(func, &obj); 

	size_t i = 0, N = 50;
	std::vector<std::thread> threads;
	for (int i = 0; i < N; ++i) {
		threads.push_back(std::thread(func, &obj));
	}

	for (int i = 0; i < N; ++i) {
		threads[i].join();
	}
}

void test2() {
	//std::thread(func, &obj); 

	size_t i = 0, N = 50;
	std::vector<std::thread> threads;
	for (int i = 0; i < N; ++i) {
		threads.push_back(std::thread(func2, &obj));
	}

	for (int i = 0; i < N; ++i) {
		threads[i].join();
	}
}

int main()
{
    std::cout << "ScopedAtomicLock\n";

	test();

	std::cout << "\n";

	test2();
}

