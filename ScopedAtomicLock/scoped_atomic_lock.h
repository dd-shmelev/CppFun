// scoped_atomic_lock.h
#pragma once
#include <atomic>
#include <assert.h>
 
struct scoped_atomic_lock final {
 
    struct barrier final : std::atomic<bool> {
 
        barrier() : std::atomic<bool>(false) {}
 
        barrier(const barrier&) = delete;
 
        ~barrier() {}
 
        barrier& operator=(const barrier&) = delete;
 
        bool is_locked() const {
            return std::atomic<bool>::load();
        }
 
    private:
 
        void lock() {
            while (std::atomic<bool>::exchange(true)) {}
        }
 
        void unlock() {
            assert(is_locked());
            std::atomic<bool>::store(false);
        }
 
        friend struct scoped_atomic_lock;
    };
 
    explicit scoped_atomic_lock(barrier& lock) : lck(lock) {
        lck.lock();
    }
 
    scoped_atomic_lock(const scoped_atomic_lock&) = delete;
 
    ~scoped_atomic_lock() {
        lck.unlock();
    }
 
private:
    barrier& lck;
};
