// Week 11 Practical: Deadlock prevention - break the CIRCULAR WAIT condition
// Fix 1: every thread locks resources in the SAME global order (A before B).
// Fix 2: std::scoped_lock locks several mutexes together using a deadlock-avoiding method.
// Compile: g++ -std=c++17 -Wall -pthread w11_deadlock_prevention.cpp -o prevention
// Run:     ./prevention
#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>
#include <string>
using namespace std;
using namespace std::chrono_literals;

mutex resourceA, resourceB;
mutex outLock;
void log(const string& s) { lock_guard<mutex> g(outLock); cout << s << endl; }

// ---- Fix 1: resource ordering. Both threads ask for A first, then B. ----
void orderedWorker(const string& name) {
    for (int round = 1; round <= 2; round++) {
        lock_guard<mutex> a(resourceA);           // always A first ...
        this_thread::sleep_for(20ms);
        lock_guard<mutex> b(resourceB);           // ... then B
        log(name + " has A and B (round " + to_string(round) + ")");
    }
}

// ---- Fix 2: acquire both at once with std::scoped_lock (C++17) ----
void scopedWorker(const string& name, mutex& m1, mutex& m2) {
    for (int round = 1; round <= 2; round++) {
        scoped_lock both(m1, m2);                 // even in opposite order, no deadlock
        log(name + " has both resources (round " + to_string(round) + ")");
        this_thread::sleep_for(20ms);
    }
}

int main() {
    cout << "Fix 1 - lock ordering:" << endl;
    thread t1(orderedWorker, "  Thread 1"), t2(orderedWorker, "  Thread 2");
    t1.join(); t2.join();

    cout << "Fix 2 - scoped_lock (threads ask in opposite order):" << endl;
    thread t3(scopedWorker, "  Thread 3", ref(resourceA), ref(resourceB));
    thread t4(scopedWorker, "  Thread 4", ref(resourceB), ref(resourceA));
    t3.join(); t4.join();

    cout << "Both programs finished - no deadlock." << endl;
    return 0;
}
