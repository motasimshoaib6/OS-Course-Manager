// Week 9 Practical: Peterson's algorithm - software solution to the critical-section problem
// Works for exactly TWO threads (thread 0 and thread 1).
// Compile: g++ -std=c++17 -O2 -Wall -pthread w09_peterson.cpp -o peterson
// Run:     ./peterson
#include <iostream>
#include <thread>
#include <atomic>
using namespace std;

const int TIMES = 1000000;
int counter = 0;                      // shared data protected by Peterson's algorithm

// std::atomic makes every read/write happen in program order (sequential consistency).
// With plain bool/int the compiler or CPU may reorder them and the algorithm breaks.
atomic<bool> flag[2] = {false, false};    // flag[i] = true -> thread i wants to enter
atomic<int>  turn{0};                     // whose turn it is to wait

void enterCriticalSection(int i) {
    int j = 1 - i;                    // the other thread
    flag[i] = true;                   // I want to enter
    turn = j;                         // but you may go first
    while (flag[j] && turn == j) {    // wait while the other wants in AND it is its turn
        // busy waiting (spinning)
    }
}

void exitCriticalSection(int i) {
    flag[i] = false;                  // I am done
}

void worker(int i) {
    for (int k = 0; k < TIMES; k++) {
        enterCriticalSection(i);
        counter++;                    // ---- critical section ----
        exitCriticalSection(i);
        // remainder section
    }
}

int main() {
    thread t0(worker, 0);
    thread t1(worker, 1);
    t0.join();
    t1.join();
    cout << "Expected counter = " << 2 * TIMES << endl;
    cout << "Actual counter   = " << counter << endl;
    cout << (counter == 2 * TIMES ? "Correct: mutual exclusion was guaranteed." : "Wrong!") << endl;
    return 0;
}
