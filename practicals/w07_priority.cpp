// Week 7 Practical: Priority CPU scheduling - non-preemptive
// Convention: a SMALLER number means a HIGHER priority (as in Silberschatz)
// Compile: g++ -std=c++17 -Wall w07_priority.cpp -o priority
// Run:     ./priority
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
using namespace std;

struct Process {
    string name;
    int arrival, burst, priority;
    int completion = 0, turnaround = 0, waiting = 0;
    bool done = false;
};

int main() {
    vector<Process> p = { {"P1", 0, 5, 2}, {"P2", 1, 3, 3}, {"P3", 2, 8, 1}, {"P4", 3, 6, 4} };
    int n = p.size(), finished = 0, time = 0;
    string order;

    while (finished < n) {
        // 1. Pick the arrived process with the highest priority (smallest number)
        int pick = -1;
        for (int i = 0; i < n; i++) {
            if (p[i].done || p[i].arrival > time) continue;
            if (pick == -1 || p[i].priority < p[pick].priority ||
                (p[i].priority == p[pick].priority && p[i].arrival < p[pick].arrival))
                pick = i;
        }
        if (pick == -1) { time++; continue; }      // CPU idle

        // 2. Run it to completion (non-preemptive)
        time += p[pick].burst;
        p[pick].completion = time;
        p[pick].turnaround = time - p[pick].arrival;
        p[pick].waiting    = p[pick].turnaround - p[pick].burst;
        p[pick].done = true;
        finished++;
        order += p[pick].name + "(" + to_string(time) + ") ";
    }

    cout << "Execution order (completion time): " << order << "\n\n";
    cout << "Process  AT  BT  Pri  CT  TAT  WT\n";
    double totalTAT = 0, totalWT = 0;
    for (const Process& x : p) {
        cout << setw(5) << x.name << setw(6) << x.arrival << setw(4) << x.burst << setw(5) << x.priority
             << setw(4) << x.completion << setw(5) << x.turnaround << setw(4) << x.waiting << "\n";
        totalTAT += x.turnaround;
        totalWT  += x.waiting;
    }
    cout << fixed << setprecision(2)
         << "\nAverage turnaround time = " << totalTAT / n
         << "\nAverage waiting time    = " << totalWT / n << "\n";
    return 0;
}
