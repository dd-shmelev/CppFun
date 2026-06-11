// WinThreadPoolAPI.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <Windows.h>
#include <vector>
#include <iostream>
#include <memory>
//#include <cstdlib>
#include <stdlib.h>
//#include <stdio.h>
#include <tchar.h>

//#include <errno.h>


// A struct to store all the data associated with a thread pool including its handle, callback func environment,
// its callback cleanup group, thread count and a vector of tasks assigned to it
struct ThreadPool {

    struct Task {
        Task() {}
        virtual ~Task() {}
        // run method is called from runFunc callback function
        virtual void run() = 0;
    };

    using Fn_t = void(__stdcall)(PTP_CALLBACK_INSTANCE, PVOID, PTP_WORK);
    using ToDoList_t = std::vector<std::unique_ptr<Task>>;

    ThreadPool() :
        m_pool(::CreateThreadpool(nullptr)),
        m_callbackEnv(TP_CALLBACK_ENVIRON()),
        m_cleanupGroup(nullptr),
        m_threadCount(0),
        m_work(nullptr) {
        // CreateThreadpool allocates a new pool of threads to execute callbacks.
        // If the function succeeds, it returns a pointer to a TP_POOL structure representing
        // the newly allocated thread pool.Applications do not modify the members of this structure.
        // If function fails, it returns NULL. To retrieve extended error information, call GetLastError.
        if (m_pool) {

            // InitializeThreadpoolEnvironment initializes a callback environment.
            ::InitializeThreadpoolEnvironment(&m_callbackEnv);
            /*
                Version	                    3	unsigned long
                Pool	                    <NULL> _TP_POOL *
                CleanupGroup	            <NULL> _TP_CLEANUP_GROUP *
                CleanupGroupCancelCallback	0x0000000000000000	void(*)(void*, void*)
                RaceDll	                    0x0000000000000000	void*
                ActivationContext	        <NULL> _ACTIVATION_CONTEXT *
                FinalizationCallback	    0x0000000000000000	void(*)(_TP_CALLBACK_INSTANCE*, void*)
                - u{ Flags = 0 s = {LongFunction = 0 Persistent = 0 Private = 0 } }	
                CallbackPriority	        TP_CALLBACK_PRIORITY_NORMAL(1)	_TP_CALLBACK_PRIORITY
                Size	                    72	unsigned long
            */

            // SetThreadpoolCallbackPool sets the thread pool to be used when generating callbacks.
            // That would set m_callbackEnv.Pool member (which is of _TP_POOL* type) to the address of m_pool.
            ::SetThreadpoolCallbackPool(&m_callbackEnv, m_pool);

            // CreateThreadpoolCleanupGroup creates a cleanup group that applications
            // can use to track one or more thread pool callbacks.
            m_cleanupGroup = ::CreateThreadpoolCleanupGroup();

            // SetThreadpoolCallbackCleanupGroup associates the specified cleanup group with the specified callback environment.
            // That would set m_callbackEnv.CleanupGroup member (which is of _TP_CLEANUP_GROUP* type) to the address stored in m_cleanupGroup.
            // NOTE: The 3rd optional parameter is the cleanup callback to be called if the cleanup group is canceled before the associated
            // object is released. The function is called when you call CloseThreadpoolCleanupGroupMembers. The pointer that is passed
            // as the 3rd parameter is stored in m_callbackEnv.CleanupGroupCancelCallback.
            // If it is not NULL then it should point to void(*)(void*,void*)
            ::SetThreadpoolCallbackCleanupGroup(&m_callbackEnv, m_cleanupGroup, (PTP_CLEANUP_GROUP_CANCEL_CALLBACK)nullptr);
        }
    }

    ~ThreadPool() {
        ::CloseThreadpool(m_pool);
    }

    //inline auto pool() const noexcept { return m_pool; }

	inline operator bool() const noexcept { return (m_pool != nullptr); }

    //inline auto& callbackEnv() noexcept { return m_callbackEnv; }
    //inline auto& cleanupGroup() noexcept { return m_cleanupGroup; }
    inline volatile auto& threadCount() noexcept { return m_threadCount; }
    
    // Returns a const reference to the to-do list
    inline const auto& toDo() const noexcept {
        return m_toDo;
    }
    
    // Returns a reference to the i-th task in the to-do list
    inline auto& toDo(size_t i) noexcept {
        return m_toDo[i];
    }

    // Adds a new task to the to-do list
    inline void toDo(Task* newTask) noexcept {
        m_toDo.emplace_back(newTask);
    }

    // Swap to-do list with the one passed as an argument
    void resetToDoList(ToDoList_t&& toDo_) {
        m_toDo.swap(toDo_);
    }


    // Step 1
    void setMinMaxThreads(size_t minThreads, size_t maxThreads = 0) {

        if (minThreads == 0)
            minThreads = 1;

        // Sets the min number of threads that the specified thread pool must make available to process callbacks.
        // If the function succeeds, it returns TRUE.
        // If the function fails, it returns FALSE.To retrieve extended error information, call GetLastError.
        if (!::SetThreadpoolThreadMinimum(m_pool, static_cast<DWORD>(minThreads))) {
			std::cerr << "SetThreadpoolThreadMinimum failed. Error: " << ::GetLastError() << std::endl;
        }

        if (maxThreads >= minThreads) {
            // Sets the max number of threads that our pool can allocate to process callbacks.
            ::SetThreadpoolThreadMaximum(m_pool, static_cast<DWORD>(maxThreads));
        }

    }

	// Step 2 - create and submit work
    void createWorkAndSubmit(Fn_t fn) {
        m_work = ::CreateThreadpoolWork(fn, static_cast<void*>(this), &m_callbackEnv);
        threadCount() = 0;
        for (int i = 0; i < m_toDo.size(); i++)
            ::SubmitThreadpoolWork(m_work);
    }

	// Step 2a - create work 
    void createWork(Fn_t fn) {
        m_work = ::CreateThreadpoolWork(fn, static_cast<void*>(this), &m_callbackEnv);
    }

	// Step 2b - submit work that was created earlier in createWork()
    void submitWork() {
        if (!m_work)
            return;
        threadCount() = 0;
        // You can post a work object one or more times (up to MAXULONG) without waiting 
        // for prior callbacks to complete. The callbacks will execute in parallel. 
        // To improve efficiency, the thread pool may throttle the threads.
        for (int i = 0; i < m_toDo.size(); i++)
            ::SubmitThreadpoolWork(m_work); // Posts a work object to the thread pool. 
            // A worker thread calls the work object's callback function.

    }

    // Step 3
    void wait(bool cancelPendingCallbacks = false) {
        // wait for all work (associated with m_work) to complete
        ::WaitForThreadpoolWorkCallbacks(m_work, (cancelPendingCallbacks ? TRUE : FALSE));
        //::CloseThreadpoolWork(m_work);
    }

	// Step 4 - optional if using cleanupGroup
    void closeWork() {
        // If there is a cleanup group associated with the work object, it is not necessary to call
        // this function
        ::CloseThreadpoolWork(m_work);
    }

	// Step 4a - close and cleanup the cleanup group members
    void closeAndCleanup(bool cancelPendingCallbacks = false) {
        ::CloseThreadpoolCleanupGroupMembers(m_cleanupGroup, (cancelPendingCallbacks ? TRUE : FALSE), NULL /*(PVOID)m_callbackEnv*/);
    }

    /*
    void runThreads(Fn_t fn) {
        auto n = static_cast<DWORD>(m_toDo.size());

        // 1. setMinMaxThreads
        // Sets the max number of threads that our pool can allocate to process callbacks.
        ::SetThreadpoolThreadMaximum(pool(), n);

        // Sets the min number of threads that the specified thread pool must make available to process callbacks.
        ::SetThreadpoolThreadMinimum(pool(), n);

        // 2. Create and submit work createAndSubmitWork(Fn_t fn)
        // CreateThreadpoolWork creates a new work object.
        // Parameters:
        // [in] pfnwk
        //      The callback function. A worker thread calls this callback each time you call SubmitThreadpoolWork
        //      to post the work object. For details, see WorkCallback.
        // [in, out, optional] pv
        //      Optional application - defined data to pass to the callback function.
        // [in, optional] pcbe
        //      A pointer to a TP_CALLBACK_ENVIRON structure that defines the environment in which to execute
        //      the callback. Use the InitializeThreadpoolEnvironment function to initialize the structure before
        //      calling this function.
        //      If this parameter is NULL, the callback executes in the default callback environment. For more
        //      information, see InitializeThreadpoolEnvironment.
        TP_WORK* work = ::CreateThreadpoolWork(fn, static_cast<void*>(this), &callbackEnv());
        threadCount() = 0;
        for (int i = 0; i < m_toDo.size(); i++) {
            ::SubmitThreadpoolWork(work);
        }

        // 3. wait for all all callbacks to complete
        // Waits for outstanding work callbacks to complete and optionally cancels
        // pending callbacks that have not yet started to execute.
        ::WaitForThreadpoolWorkCallbacks(
            work, 
            FALSE // fCancelPendingCallbacks
            );

        // 4. close and cleanup
        // CloseThreadpoolWork Releases the specified work object.
        // The work object is freed immediately if there are no outstanding callbacks; otherwise,
        // the work object is freed asynchronously after the outstanding callbacks complete.
        //
        // If there is a cleanup group associated with the work object, it is not necessary to call
        // this function; calling the CloseThreadpoolCleanupGroupMembers function releases the work,
        // wait, and timer objects associated with the cleanup group.
        //::CloseThreadpoolWork(work);

        // CloseThreadpoolCleanupGroupMembers releases the members of the specified cleanup group,
        // waits for all callback functions to complete, and optionally cancels any outstanding
        // callback functions.

        //_In_ BOOL fCancelPendingCallbacks,
        //_Inout_opt_ PVOID pvCleanupContext

        ::CloseThreadpoolCleanupGroupMembers(cleanupGroup(), FALSE, NULL);
    }

    void runThreads(Fn_t fn, ToDoList_t&& toDo_) {
        m_toDo.swap(toDo_);
        runThreads(fn);
    }
    */

private:
    PTP_POOL m_pool;
    TP_CALLBACK_ENVIRON m_callbackEnv;
    PTP_CLEANUP_GROUP m_cleanupGroup;
    volatile LONG64 m_threadCount;

    ToDoList_t m_toDo;

    // Work object is associated with callback function
    TP_WORK* m_work;
};


void __stdcall ThreadPoolFunc([[maybe_unused]] PTP_CALLBACK_INSTANCE instance, PVOID context, PTP_WORK pWork)
{
    //auto callbackInstance = static_cast<const TP_CALLBACK_INSTANCE*>(instance);

    ThreadPool& pool = *(static_cast<ThreadPool*>(context));

    // InterlockedIncrement64 - increments (increases by one) the value of 
    // the specified 64-bit variable as an atomic operation.
    auto id = ::InterlockedIncrement64(&(pool.threadCount()));
    const auto tid = (id - 1) % pool.toDo().size();
    pool.toDo(tid)->run();
}


void __stdcall ProphetThreadPoolFunc([[maybe_unused]] PTP_CALLBACK_INSTANCE instance, [[maybe_unused]] PVOID context, [[maybe_unused]] PTP_WORK pWork)
{
    auto callbackInstance = static_cast<const TP_CALLBACK_INSTANCE*>(instance);

    auto& pool = *(static_cast<ThreadPool*>(context));

    auto workObject = static_cast<TP_WORK*>(pWork);

    // InterlockedIncrement64 - increments (increases by one) the value of 
    // the specified 64-bit variable as an atomic operation.
    auto id = ::InterlockedIncrement64(&(pool.threadCount()));
    const auto tid = (id - 1) % pool.toDo().size();
    pool.toDo(tid)->run();
}


void __stdcall runFunc_(
    // instance [in, out]
    // A TP_CALLBACK_INSTANCE structure defines the callback instance. Applications do 
    // not modify the members of this structure. 
    // instance can be passed to one of the following functions :
    // - SetEventWhenCallbackReturns
    // - ReleaseSemaphoreWhenCallbackReturns
    // - LeaveCriticalSectionWhenCallbackReturns
    // - ReleaseMutexWhenCallbackReturns
    // - FreeLibraryWhenCallbackReturns
    // - CallbackMayRunLong
    // - DisassociateCurrentThreadFromCallback  
    [[maybe_unused]] PTP_CALLBACK_INSTANCE instance,

    // Context [in, out, optional]
    // The application-defined data. In our example it is a pointer to ThreadPool object (see struct ThreadPool)
    [[maybe_unused]] PVOID context,

    // Work [in, out]
    // A TP_WORK structure that defines the work object that generated the callback.
    // It is created by ::CreateThreadpoolWork(runFunc, static_cast<void*>(cntx), &cntx->cbe() /*env*/) function
    [[maybe_unused]] PTP_WORK pWork
)
{
    const TP_CALLBACK_INSTANCE* callback_inst = static_cast<const TP_CALLBACK_INSTANCE*>(instance);

    ThreadPool& cntx = *((ThreadPool*)context);

    // InterlockedIncrement - increments (increases by one) the value of the specified 32-bit variable as an atomic operation.
    // To operate on 64-bit values, use the InterlockedIncrement64 function.
    // The function returns the resulting incremented value.
    const LONG64 id = ::InterlockedIncrement64(&(cntx.threadCount()));

    auto tid = (id - 1) % cntx.toDo().size();
    cntx.toDo()[tid]->run();
}


struct MyTask1 : public ThreadPool::Task {
    MyTask1() = delete;
    MyTask1(size_t threadID, size_t nThreads, std::vector<int>& vec) : m_id(threadID), m_n(nThreads), m_myvec(vec) {}
    virtual ~MyTask1() {
        for (size_t i = (m_myvec.size() * m_id) / m_n; i < (m_myvec.size() * (m_id + 1)) / m_n; i++)
            int iii = 0;
    }

    // run() method is called from runFunc() callback function
    void run() override {
        for (size_t i = (m_myvec.size() * m_id) / m_n; i < (m_myvec.size() * (m_id + 1)) / m_n; i++)
            m_myvec[i]++; //and let's assume myvec is properly sized
    }

protected:
    size_t m_id;
    size_t m_n; // number of worker threads
    std::vector<int>& m_myvec;
};

struct MyTask2 : public MyTask1 {
    MyTask2() = delete;
    MyTask2(size_t threadID, size_t nThreads, std::vector<int>& vec) : MyTask1(threadID, nThreads, vec) {}
    virtual ~MyTask2() {}

    // run() method is called from runFunc() callback function
    void run() override {
        for (size_t i = (m_myvec.size() * m_id) / m_n; i < (m_myvec.size() * (m_id + 1)) / m_n; i++)
            m_myvec[i]--; //and let's assume myvec is properly sized
    }
};

/// <summary>
/// ///////////////////////////////////////////////////////////////////////////////////


void Test1()
{
    ThreadPool myPool;
    if (!myPool) {
        std::cerr << "Failed to create a thread pool.";
        return;
    }

    std::vector<int> vec(10000, 0);

    // all task classes should be derived from Task
    for (int i = 0; i < 10; i++)
        myPool.toDo(i % 2 == 1
            ? new MyTask1(/* threadID */ i, /* nThreads */ 10, /* data vector */ vec)
            : new MyTask2(/* threadID */ i, /* nThreads */ 10, /* data vector */ vec));

    //runThreads(&myPool);
    //runThreads(&myPool);
    //runThreads(&myPool);


    //myPool.runThreads(ThreadPoolFunc, std::move(toDoList));

    ///////////////////////////////////////////////////////

    myPool.setMinMaxThreads(3); // do it once

    //myPool.createWorkAndSubmit(ThreadPoolFunc);
    myPool.createWork(ThreadPoolFunc);
    myPool.submitWork();
    myPool.wait();

    // Can we resubmit the same work here?
    myPool.submitWork();
    myPool.wait();

    // all task classes should be derived from Task
    myPool.resetToDoList({});
    for (int i = 0; i < 10; i++)
        myPool.toDo(i % 2 == 1
            ? new MyTask2(/* threadID */ i, /* nThreads */ 10, /* data vector */ vec)
            : new MyTask1(/* threadID */ i, /* nThreads */ 10, /* data vector */ vec)
        );

    myPool.submitWork();
    myPool.wait();

    ////////////
    ThreadPool::ToDoList_t toDoList;

    for (int i = 0; i < 5; i++)
        toDoList.emplace_back(i % 2 == 1
            ? new MyTask1(/* threadID */ i, /* nThreads */ 5, /* data vector */ vec)
            : new MyTask2(/* threadID */ i, /* nThreads */ 5, /* data vector */ vec));

    myPool.resetToDoList(std::move(toDoList));
    //////////////////

    myPool.submitWork();
    myPool.wait();

    myPool.closeAndCleanup();

}

////////////////////////////////////////////////////////////////////////////////////////////

class CalcResData {
    std::vector<double> v_A, v_B, v_C;

    void calcA() {
        for (std::vector<double>::size_type t = 0; t < 100; ++t) {
            if (t == 0)
                v_A[t] = 1.;
            else
                v_A[t] = v_A[t - 1] * 0.99;
        }
    }

    void calcB() {
        for (std::vector<double>::size_type t = 0; t < 100; ++t) {
            if (t == 0)
                v_B[t] = 10.;
            else
                v_B[t] = v_B[t - 1] * 0.99;
        }
    }

    void calcC() {
        for (std::vector<double>::size_type t = 0; t < 100; ++t) {
            if (t == 0)
                v_C[t] = 1.;
            else
                v_C[t] = v_C[t - 1] * (-0.99);
        }
    }

public:
    CalcResData() {
        v_A.resize(101, 0.);
        v_B.resize(101, 0.);
        v_C.resize(101, 0.);
    }

    void reset() {
        std::fill(v_A.begin(), v_A.end(), 0.);
        std::fill(v_B.begin(), v_B.end(), 0.);
        std::fill(v_C.begin(), v_C.end(), 0.);
	}

    const auto& getA() const noexcept { return v_A; }
    const auto& getB() const noexcept { return v_B; }
    const auto& getC() const noexcept { return v_C; }

	// Each CalcTask (derived from ThreadPool::Task) object will call this method with its threadId and total number of threads.
	// Based on the threadId, the appropriate calculation method is called. Calculation splitting logic is defined here
    void calc(size_t threadId, [[maybe_unused]] size_t nThreads) {
        switch (threadId)
        {
        case 0: calcA(); return;
        case 1: calcB(); return;
        case 2: calcC(); return;
        }
    }

};


struct CalcTask : public ThreadPool::Task {
    CalcTask() = delete;
    CalcTask(size_t threadID, size_t nThreads, CalcResData& data) : m_id(threadID), m_n(nThreads), m_data(data) {}
    virtual ~CalcTask() {
        //for (size_t i = (m_myvec.size() * m_id) / m_n; i < (m_myvec.size() * (m_id + 1)) / m_n; i++)
        //    int iii = 0;
    }

    // run() method is called from runFunc() callback function
    void run() override {
		m_data.calc(m_id, m_n); // just pass the thread id and total number of threads
    }

protected:
    size_t m_id; // thread id
    size_t m_n; // number of worker threads
    //std::vector<int>& m_myvec;
    CalcResData& m_data;
};


void Test2()
{
    ThreadPool myPool;
    if (!myPool) {
        std::cerr << "Failed to create a thread pool.";
        return;
    }

    CalcResData data;

    // all task classes should be derived from Task
    for (int i = 0; i < 3; i++)
        myPool.toDo(new CalcTask(/* threadID */ i, /* nThreads */ 2, /* data vector */ data));

    myPool.setMinMaxThreads(15, 8);

    myPool.createWork(ProphetThreadPoolFunc);
    std::cout << "myPool.threadCount() = " << myPool.threadCount() << std::endl;
    myPool.submitWork();
    std::cout << "myPool.threadCount() = " << myPool.threadCount() << std::endl;
    myPool.wait();

    // Can we resubmit the same work here? Yes, we can!
    // Reset the data in the vectors to visually
    // demonstrate that the entire toDo list is being reprocessed.
    data.reset();
    myPool.submitWork();
    myPool.wait();


    myPool.closeAndCleanup();

}


std::wstring GetEnvVar(const std::wstring& varname)
{
    std::wstring s;

    wchar_t* pValue;
    size_t len;
    const errno_t err = _tdupenv_s(&pValue, &len, varname.c_str());
    if (!err && pValue)
    {
        s = pValue;
        free(pValue);
    }
    return s;
}


int main() {

    std::wstring s = GetEnvVar(L"PATH");

    //Test1();

    Test2();


    // now, vec should be == std::vector<int>(10000, 3);      
    return 0;
}

