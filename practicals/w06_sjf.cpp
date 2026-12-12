// Week 6 Practical: SJF (Shortest Job First) CPU scheduling - non-preemptive
// Compile: g++ -std=c++17 -Wall w06_sjf.cpp -o sjf
// Run:     ./sjf
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
using namespace std;

struct Process {
    string name;
    int arrival, burst;
    int completion = 0, turnaround = 0, waiting = 0;
    bool done = false;
};

int main() {
    vector<Process> p = { {"P1", 0, 5}, {"P2", 1, 3}, {"P3", 2, 8}, {"P4", 3, 6} };
    int n = p.size(), finished = 0, time = 0;
    string order;

    while (finished < n) {
        // 1. Among processes that have ARRIVED and are not done, pick the shortest burst
        int pick = -1;
        for (int i = 0; i < n; i++) {
            if (p[i].done || p[i].arrival > time) continue;
            if (pick == -1 || p[i].burst < p[pick].burst ||
                (p[i].burst == p[pick].burst && p[i].arrival < p[pick].arrival))
                pick = i;                          // tie: earlier arrival wins (FCFS)
        }
        if (pick == -1) { time++; continue; }      // nobody has arrived yet: CPU idle

        // 2. Non-preemptive: the chosen process runs until it finishes
        time += p[pick].burst;
        p[pick].completion = time;
        p[pick].turnaround = time - p[pick].arrival;
        p[pick].waiting    = p[pick].turnaround - p[pick].burst;
        p[pick].done = true;
        finished++;
        order += p[pick].name + "(" + to_string(time) + ") ";
    }

    cout << "Execution order (completion time): " << order << "\n\n";
    cout << "Process  AT  BT  CT  TAT  WT\n";
    double totalTAT = 0, totalWT = 0;
    for (const Process& x : p) {
        cout << setw(5) << x.name << setw(6) << x.arrival << setw(4) << x.burst
             << setw(4) << x.completion << setw(5) << x.turnaround << setw(4) << x.waiting << "\n";
        totalTAT += x.turnaround;
        totalWT  += x.waiting;
    }
    cout << fixed << setprecision(2)
         << "\nAverage turnaround time = " << totalTAT / n
         << "\nAverage waiting time    = " << totalWT / n << "\n";
    return 0;
}
