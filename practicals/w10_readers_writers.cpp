// Week 10 Practical: First readers-writers problem using semaphores
// Many readers may read together; a writer needs the data alone.
// Compile: g++ -std=c++17 -Wall -pthread w10_readers_writers.cpp -o readers_writers
// Run:     ./readers_writers
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <vector>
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

Semaphore rw_mutex(1);      // held by a writer, or by the group of readers
Semaphore mutexSem(1);      // protects read_count
int read_count = 0;         // how many readers are reading now
int sharedData = 0;         // the shared "database"
mutex outLock;

void log(const string& s) { lock_guard<mutex> g(outLock); cout << s << endl; }

void writer(int id) {
    rw_mutex.wait();                                   // exclusive access
    sharedData += 10;
    log("Writer " + to_string(id) + " wrote value " + to_string(sharedData));
    this_thread::sleep_for(chrono::milliseconds(50));
    rw_mutex.signal();
}

void reader(int id) {
    mutexSem.wait();
    read_count++;
    int together = read_count;                         // copy taken while protected
    if (read_count == 1) rw_mutex.wait();              // first reader locks out writers
    mutexSem.signal();

    log("  Reader " + to_string(id) + " read value " + to_string(sharedData) +
        "  (readers inside: " + to_string(together) + ")");
    this_thread::sleep_for(chrono::milliseconds(30));  // reading...

    mutexSem.wait();
    read_count--;
    if (read_count == 0) rw_mutex.signal();            // last reader lets writers in
    mutexSem.signal();
}

int main() {
    vector<thread> t;
    t.emplace_back(writer, 1);
    this_thread::sleep_for(chrono::milliseconds(10));
    for (int i = 1; i <= 3; i++) t.emplace_back(reader, i);
    t.emplace_back(writer, 2);
    for (int i = 4; i <= 5; i++) t.emplace_back(reader, i);
    for (thread& th : t) th.join();
    cout << "Final value = " << sharedData << endl;
    return 0;
}
