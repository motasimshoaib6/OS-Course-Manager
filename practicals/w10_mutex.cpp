// Week 10 Practical: Mutex locks - fixing the race condition with std::mutex
// Compile: g++ -std=c++17 -O2 -Wall -pthread w10_mutex.cpp -o mutex_demo
// Run:     ./mutex_demo
#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
using namespace std;

const int TIMES = 1000000;
int counter = 0;            // shared data
mutex counterLock;          // protects 'counter'

void increment() {
    for (int i = 0; i < TIMES; i++) {
        lock_guard<mutex> guard(counterLock);   // acquire(): lock now ...
        counter++;                              // critical section
    }                                           // ... release(): unlocked automatically here
}

// A shared bank account: the mutex makes "check balance then withdraw" one safe step
int balance = 1000;
mutex accountLock;

void withdraw(const string& who, int amount) {
    lock_guard<mutex> guard(accountLock);
    if (balance >= amount) {
        balance -= amount;
        cout << who << " withdrew " << amount << ", balance now " << balance << endl;
    } else {
        cout << who << " tried " << amount << " - refused, balance only " << balance << endl;
    }
}

int main() {
    thread t1(increment), t2(increment);
    t1.join(); t2.join();
    cout << "Counter = " << counter << " (expected " << 2 * TIMES << ")\n\n";

    vector<thread> people;
    people.emplace_back(withdraw, "Ali  ", 700);
    people.emplace_back(withdraw, "Sara ", 500);
    people.emplace_back(withdraw, "Ahmed", 200);
    for (thread& p : people) p.join();
    cout << "Final balance = " << balance << " (never below 0)" << endl;
    return 0;
}
