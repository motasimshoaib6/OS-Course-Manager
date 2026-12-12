// Week 10 Practical: Dining philosophers - deadlock-free MONITOR solution (Silberschatz)
// A philosopher picks up chopsticks only when BOTH neighbours are not eating.
// Compile: g++ -std=c++17 -Wall -pthread w10_dining_philosophers.cpp -o dining
// Run:     ./dining
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <chrono>
#include <string>
using namespace std;

const int N = 5;
const int MEALS = 2;

class DiningMonitor {
    enum State { THINKING, HUNGRY, EATING };
    State state[N];
    mutex m;                          // only one thread inside the monitor at a time
    condition_variable self[N];       // one condition variable per philosopher

    int left(int i)  { return (i + N - 1) % N; }
    int right(int i) { return (i + 1) % N; }

    void test(int i) {                // can philosopher i start eating?
        if (state[i] == HUNGRY && state[left(i)] != EATING && state[right(i)] != EATING) {
            state[i] = EATING;
            self[i].notify_one();
        }
    }
public:
    DiningMonitor() { for (int i = 0; i < N; i++) state[i] = THINKING; }

    void pickup(int i) {
        unique_lock<mutex> lock(m);
        state[i] = HUNGRY;
        test(i);
        self[i].wait(lock, [&] { return state[i] == EATING; });   // wait until allowed to eat
        cout << "Philosopher " << i << " is EATING" << endl;
    }
    void putdown(int i) {
        unique_lock<mutex> lock(m);
        state[i] = THINKING;
        cout << "Philosopher " << i << " finished, thinking" << endl;
        test(left(i));                // maybe a neighbour can eat now
        test(right(i));
    }
};

DiningMonitor table;

void philosopher(int i) {
    for (int meal = 0; meal < MEALS; meal++) {
        this_thread::sleep_for(chrono::milliseconds(10 * i));   // thinking
        table.pickup(i);
        this_thread::sleep_for(chrono::milliseconds(40));       // eating
        table.putdown(i);
    }
}

int main() {
    vector<thread> ph;
    for (int i = 0; i < N; i++) ph.emplace_back(philosopher, i);
    for (thread& t : ph) t.join();
    cout << "Every philosopher ate " << MEALS << " times. No deadlock." << endl;
    return 0;
}
