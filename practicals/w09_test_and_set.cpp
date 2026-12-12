// Week 9 Practical: Hardware solutions - test_and_set() and compare_and_swap() spinlocks
// Compile: g++ -std=c++17 -O2 -Wall -pthread w09_test_and_set.cpp -o tas
// Run:     ./tas
#include <iostream>
#include <thread>
#include <atomic>
#include <vector>
using namespace std;

// ---- Lock 1: test_and_set ----
// atomic_flag::test_and_set() sets the flag to true and returns the OLD value
// in ONE indivisible hardware instruction.
class TASLock {
    atomic_flag locked = ATOMIC_FLAG_INIT;
public:
    void acquire() { while (locked.test_and_set()) { /* spin */ } }
    void release() { locked.clear(); }
};

// ---- Lock 2: compare_and_swap ----
// compare_exchange_strong(expected, 1): if value == expected (0) set it to 1 and return true,
// otherwise return false. Also one indivisible instruction.
class CASLock {
    atomic<int> value{0};
public:
    void acquire() {
        int expected = 0;
        while (!value.compare_exchange_strong(expected, 1))
            expected = 0;             // CAS failed: reset expected and try again
    }
    void release() { value = 0; }
};

template <typename Lock>
int runTest(Lock& lock, int threads, int times) {
    int counter = 0;
    vector<thread> pool;
    for (int t = 0; t < threads; t++)
        pool.emplace_back([&] {
            for (int k = 0; k < times; k++) {
                lock.acquire();
                counter++;            // critical section
                lock.release();
            }
        });
    for (thread& th : pool) th.join();
    return counter;
}

int main() {
    const int THREADS = 4, TIMES = 250000;
    TASLock tas;
    CASLock cas;
    cout << "Expected counter           = " << THREADS * TIMES << endl;
    cout << "With test_and_set lock     = " << runTest(tas, THREADS, TIMES) << endl;
    cout << "With compare_and_swap lock = " << runTest(cas, THREADS, TIMES) << endl;
    return 0;
}
