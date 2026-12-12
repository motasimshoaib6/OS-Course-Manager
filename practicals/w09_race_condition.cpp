// Week 9 Practical: Race condition - two threads update a shared counter with NO synchronization
// Compile: g++ -std=c++17 -O0 -Wall -pthread w09_race_condition.cpp -o race
// Run:     ./race      (run it 3-4 times: the wrong answer changes every time)
#include <iostream>
#include <thread>
using namespace std;

const int TIMES = 1000000;
volatile int counter = 0;           // shared data (volatile only stops the compiler from
                                    // optimising the loop away - it does NOT make it safe)

void increment() {
    for (int i = 0; i < TIMES; i++)
        counter = counter + 1;      // NOT atomic: load -> add -> store (3 machine steps)
}

int main() {
    thread t1(increment);
    thread t2(increment);
    t1.join();
    t2.join();

    cout << "Expected counter = " << 2 * TIMES << endl;
    cout << "Actual counter   = " << counter << endl;
    if (counter != 2 * TIMES)
        cout << "Lost updates     = " << 2 * TIMES - counter << "  <-- RACE CONDITION" << endl;
    return 0;
}
