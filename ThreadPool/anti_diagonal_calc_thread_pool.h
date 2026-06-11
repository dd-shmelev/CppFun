#pragma once
#include "thread_pool.h"
#include <iostream>

// Define a thread_pool class for anti_diagonal calculations

class anti_diagonal_calc_thread_pool : public thread_pool<void> {
public:
	using FUNCS = std::vector<std::function<void(int)>>;

	explicit anti_diagonal_calc_thread_pool(size_t sz) : thread_pool<void>(sz) {}

	void reset(FUNCS* _funcs, int _firstT, int _lastT) noexcept {
		assert(_funcs);
		funcs = _funcs;
		n_f = static_cast<int>(funcs->size());
		assert(_firstT >= 0 && _lastT >= 0);
		firstT = _firstT;
		lastT = _lastT;

		if (firstT <= lastT) {
			// ascending
			triangle_sz = n_t = lastT - firstT + 1;
			if (n_f < triangle_sz)
				triangle_sz = n_f;
		}
		else if (firstT > lastT) {
			// descending
			triangle_sz = n_t = firstT - lastT + 1;
			if (n_f < triangle_sz)
				triangle_sz = n_f;
		}
		--triangle_sz; // exclude full diagonal
	}

	inline void run_calc_group() {
		if (firstT <= lastT)
			run_ascending();
		else
			run_descending();
	}

private:
	using DIAGONAL = std::list<std::pair<int, int>>;

	void nw_triangle(std::list<DIAGONAL>& lst) { // ascending group
		assert(firstT <= lastT);
		lst.clear();
		for (int n = 0; n < triangle_sz; ++n) {
			auto it = lst.insert(lst.end(), DIAGONAL());
			for (int m = n; m >= 0; --m) {
				it->emplace_back(n - m, firstT + m);
			}
		}
		prepare_tasks_and_run(lst);
	}

	void we_antidiagonals(std::list<DIAGONAL>& lst) { // ascending group
		assert(firstT <= lastT);
		lst.clear();
		for (int n = triangle_sz; n < n_t; ++n) {
			auto it = lst.insert(lst.end(), DIAGONAL());
			for (int m = 0; m < n_f; ++m) {
				it->emplace_back(m, firstT + n - m);
			}
		}
		prepare_tasks_and_run(lst);
	}

	void ns_antidiagonals(std::list<DIAGONAL>& lst) { // ascending group
		assert(firstT <= lastT);
		lst.clear();
		for (int n = triangle_sz; n < n_f; ++n) {
			auto it = lst.insert(lst.end(), DIAGONAL());
			for (int m = 0; m < n_t; ++m) {
				it->emplace_back(n - m, firstT + m);
			}
		}
		prepare_tasks_and_run(lst);
	}

	void se_triangle(std::list<DIAGONAL>& lst) { // ascending group
		assert(firstT <= lastT);
		lst.clear();
		for (int n = 0; n < triangle_sz; ++n) {
			auto it = lst.insert(lst.end(), DIAGONAL());
			for (int m = n + 1; m <= triangle_sz; ++m) {
				it->emplace_back(n_f + n - m, lastT - triangle_sz + m);
			}
		}
		prepare_tasks_and_run(lst);
	}

	void ne_triangle(std::list<DIAGONAL>& lst) { // descending group
		assert(firstT > lastT);
		lst.clear();
		for (int p = 0; p < triangle_sz; ++p) {
			auto it = lst.insert(lst.end(), DIAGONAL());
			for (int q = 0; q <= p; ++q) {
				it->emplace_back(p - q, firstT - q); // in a descending group firstT > lastT
			}
		}
		prepare_tasks_and_run(lst);
	}

	void ew_diagonals(std::list<DIAGONAL>& lst) { // descending group
		assert(firstT > lastT);
		lst.clear();
		for (int n = n_t - triangle_sz; n > 0; --n) {
			auto it = lst.insert(lst.end(), DIAGONAL());
			for (int m = 0; m < n_f; ++m) {
				it->emplace_back(m, lastT + n + m - 1);
			}
		}
		prepare_tasks_and_run(lst);
	}

	void ns_diagonals(std::list<DIAGONAL>& lst) { // descending group
		assert(firstT > lastT);
		lst.clear();
		for (int n = triangle_sz; n < n_f; ++n) {
			auto it = lst.insert(lst.end(), DIAGONAL());
			for (int m = 0; m < n_t; ++m) {
				it->emplace_back(n - m, firstT + m);
			}
		}
		prepare_tasks_and_run(lst);
	}

	void sw_triangle(std::list<DIAGONAL>& lst) { // descending group
		assert(firstT > lastT);
		lst.clear();
		for (int p = 0; p < triangle_sz; ++p) {
			auto it = lst.insert(lst.end(), DIAGONAL());
			for (int q = 0; q < triangle_sz - p; ++q) {
				it->emplace_back(n_f - triangle_sz + p + q, lastT + q);
			}
		}
		prepare_tasks_and_run(lst);
	}

	void prepare_tasks_and_run(std::list<DIAGONAL>& lst) {
		std::for_each(lst.begin(), lst.end(),
			[&](DIAGONAL& d) {
				std::for_each(d.begin(), d.end(), [&](std::pair<int, int>& p) {
					auto f = (*funcs)[p.first];
					auto tsk = new TASK(std::bind(f, p.second)); // create a task
					std::cout << p.first << " (" << p.second << ")" << std::endl;
					assert(tsk);
					tasks.push_back(tsk); // add it to the list of tasks
					});
				run_parallel_tasks(); // run the tasks and then destroy them and clear the list of tasks
			}
		);
	}

	void run_ascending() {

		std::list<DIAGONAL> lst;

		// first triangle
		nw_triangle(lst);

		std::cout << "------ antidiagonals\n";

		if (n_t >= n_f)
		{
			// we have more time intervals than variables
			we_antidiagonals(lst);

			std::cout << "------ triangle " << n_f << " " << n_t << "\n";

			se_triangle(lst);
		}
		else
		{
			// we have more variables than time intervals
			ns_antidiagonals(lst);

			std::cout << "------ triangle " << n_f << " " << n_t << "\n";

			se_triangle(lst);
		}
		std::cout << "------ end\n";
	}

	void run_descending() {

		std::list<DIAGONAL> lst;

		// first triangle
		ne_triangle(lst);

		std::cout << "------ diagonals\n";

		if (n_t >= n_f)
		{
			// we have more time intervals than variables
			ew_diagonals(lst);

			std::cout << "------ triangle " << n_f << " " << n_t << "\n";

			sw_triangle(lst);
		}
		else
		{
			// we have more vars than time intervals
			ns_diagonals(lst);

			std::cout << "------ triangle " << n_f << " " << n_t << "\n";

			sw_triangle(lst);
		}
		std::cout << "------ end\n";
	}

	void run_parallel_tasks() {

		std::list<RESULT> results;

		// get futures
		std::for_each(tasks.begin(), tasks.end(),
			[&results](TASK* tsk) { results.push_back(tsk->get_future()); });

		// run
		bool success = run(tasks);

		if (success) {
			// wait for all tasks to complete
			std::for_each(results.begin(), results.end(),
				[](RESULT& r) { r.get(); });
		}
		else {
			std::cout << "error";
		}

		results.clear();

		// clear task list
		std::for_each(tasks.begin(), tasks.end(),
			[](TASK* tsk) { delete tsk; });
		tasks.clear();
	}

	FUNCS* funcs = nullptr;
	int n_f = 0;
	int firstT = 0;
	int lastT = 0;
	int n_t = 0;
	int triangle_sz = 0;

	std::list<TASK*> tasks;
};
