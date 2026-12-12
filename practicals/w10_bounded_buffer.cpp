// Week 10 Practical: Bounded-buffer (producer-consumer) problem using semaphores
// Semaphores: mutex = 1, empty = N, full = 0   (Silberschatz, Chapter 6/7)
// Compile: g++ -std=c++17 -Wall -pthread w10_bounded_buffer.cpp -o bounded_buffer
// Run:     ./bounded_buffer
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>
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

const int N = 5;                 // buffer size
const int ITEMS = 10;            // items to produce
int buffer[N];
int in = 0, out = 0;             // circular buffer positions

Semaphore emptySlots(N);         // counts empty slots   (starts at N)
Semaphore fullSlots(0);          // counts full slots    (starts at 0)
Semaphore mutexSem(1);           // binary semaphore: one thread touches the buffer at a time

void producer() {
    for (int item = 1; item <= ITEMS; item++) {
        emptySlots.wait();       // wait for an empty slot
        mutexSem.wait();
        buffer[in] = item;
        cout << "Produced " << item << " into slot " << in << endl;
        in = (in + 1) % N;
        mutexSem.signal();
        fullSlots.signal();      // one more full slot
        this_thread::sleep_for(chrono::milliseconds(20));
    }
}

void consumer() {
    for (int k = 1; k <= ITEMS; k++) {
        fullSlots.wait();        // wait for a full slot
        mutexSem.wait();
        int item = buffer[out];
        cout << "            Consumed " << item << " from slot " << out << endl;
        out = (out + 1) % N;
        mutexSem.signal();
        emptySlots.signal();     // one more empty slot
        this_thread::sleep_for(chrono::milliseconds(50));   // consumer is slower
    }
}

int main() {
    thread p(producer), c(consumer);
    p.join();
    c.join();
    cout << "All " << ITEMS << " items produced and consumed in order." << endl;
    return 0;
}
