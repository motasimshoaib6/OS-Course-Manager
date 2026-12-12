// Week 4 Practical: First threads with std::thread
// Compile: g++ -std=c++17 -Wall -pthread w04_std_thread.cpp -o threads
// Run:     ./threads
#include <iostream>
#include <thread>
#include <vector>
#include <string>
using namespace std;

void task(int id, string job) {
    string line = "  Thread " + to_string(id) + " is doing: " + job + "\n";
    cout << line;                        // one string = one output line
}

int main() {
    cout << "Main thread started. CPU cores: " << thread::hardware_concurrency() << endl;

    // 1. Create threads that run a normal function with arguments
    vector<thread> workers;
    workers.emplace_back(task, 1, "reading a file");
    workers.emplace_back(task, 2, "checking spelling");
    workers.emplace_back(task, 3, "auto-saving");

    // 2. A thread can also run a lambda (small unnamed function)
    thread extra([] { cout << "  Lambda thread says hello\n"; });

    // 3. join() = wait for each thread to finish
    for (thread& t : workers) t.join();
    extra.join();

    cout << "All threads finished. Main thread ends." << endl;
    return 0;
}
