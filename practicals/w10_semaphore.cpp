// Week 10 Practical: Counting semaphore - at most 2 threads may use the printers at once
// Compile: g++ -std=c++17 -Wall -pthread w10_semaphore.cpp -o semaphore
// Run:     ./semaphore
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <atomic>
#include <chrono>
#include <string>
using namespace std;

// Counting semaphore built from a mutex + condition variable (works in any C++11 compiler)
class Semaphore {
    mutex m;
    condition_variable cv;
    int value;
public:
    explicit Semaphore(int initial) : value(initial) {}
    void wait() {                       // also called P() or down()
        unique_lock<mutex> lock(m);
        cv.wait(lock, [this] { return value > 0; });   // block (no busy waiting) while value == 0
        value--;
    }
    void signal() {                     // also called V() or up()
        { lock_guard<mutex> lock(m); value++; }
        cv.notify_one();                // wake one waiting thread
    }
};

Semaphore printers(2);          // 2 printers = 2 resources -> initial value 2
atomic<int> inside{0};          // how many threads are printing right now
atomic<int> maxInside{0};       // the highest value ever seen
mutex outLock;                  // keeps output lines from mixing

void log(const string& s) { lock_guard<mutex> g(outLock); cout << s << endl; }

void printJob(int id) {
    printers.wait();                                    // take a printer (or block)
    int now = ++inside;
    if (now > maxInside) maxInside = now;
    log("Student " + to_string(id) + " is printing   (printers in use: " + to_string(now) + ")");
    this_thread::sleep_for(chrono::milliseconds(100));  // printing...
    --inside;
    log("Student " + to_string(id) + " finished");
    printers.signal();                                  // give the printer back
}

int main() {
    vector<thread> students;
    for (int i = 1; i <= 5; i++) students.emplace_back(printJob, i);
    for (thread& t : students) t.join();
    cout << "Maximum printers used at the same time = " << maxInside << " (never more than 2)" << endl;
    return 0;
}
