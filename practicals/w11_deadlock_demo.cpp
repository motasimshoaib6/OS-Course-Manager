// Week 11 Practical: Creating a deadlock with two threads and two resources (circular wait)
// Thread 1 locks A then B.  Thread 2 locks B then A.
// A normal lock() would wait FOREVER, so we use try_lock_for(2 seconds) to detect it and stop.
// Compile: g++ -std=c++17 -Wall -pthread w11_deadlock_demo.cpp -o deadlock
// Run:     ./deadlock
#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>
#include <string>
using namespace std;
using namespace std::chrono_literals;

timed_mutex resourceA, resourceB;   // two resources, one instance each
mutex outLock;
void log(const string& s) { lock_guard<mutex> g(outLock); cout << s << endl; }

void worker(const string& name, timed_mutex& first, const string& firstName,
                                timed_mutex& second, const string& secondName) {
    first.lock();                                          // HOLD the first resource
    log(name + " holds " + firstName);
    this_thread::sleep_for(100ms);                         // give the other thread time to grab its first resource

    log(name + " waits for " + secondName + " ...");       // ... and WAIT for the second one
    if (second.try_lock_for(2s)) {
        log(name + " got " + secondName + " only because the other thread gave up (recovery)");
        second.unlock();
    } else {
        log(name + " waited 2 s for " + secondName + " -> DEADLOCK detected, releasing " + firstName);
    }
    first.unlock();
}

int main() {
    thread t1(worker, "Thread 1", ref(resourceA), "A", ref(resourceB), "B");
    thread t2(worker, "Thread 2", ref(resourceB), "B", ref(resourceA), "A");
    t1.join();
    t2.join();
    cout << "\nAll four conditions held: mutual exclusion, hold and wait,\n"
            "no preemption, and circular wait (T1 -> B -> T2 -> A -> T1)." << endl;
    return 0;
}
