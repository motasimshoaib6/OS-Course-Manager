// Week 7 Practical: Round Robin (RR) CPU scheduling - preemptive, time quantum
// Compile: g++ -std=c++17 -Wall w07_round_robin.cpp -o rr
// Run:     ./rr
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <queue>
using namespace std;

struct Process {
    string name;
    int arrival, burst;
    int remaining = 0, completion = 0, turnaround = 0, waiting = 0, response = -1;
};

int main() {
    vector<Process> p = { {"P1", 0, 5}, {"P2", 1, 3}, {"P3", 2, 8}, {"P4", 3, 6} };
    const int quantum = 2;
    int n = p.size();
    for (Process& x : p) x.remaining = x.burst;

    queue<int> ready;                  // the ready queue holds process indexes
    vector<bool> added(n, false);
    int time = 0, finished = 0;
    string gantt;

    // helper: move every process that has arrived by 'time' into the ready queue
    auto admit = [&]() {
        for (int i = 0; i < n; i++)
            if (!added[i] && p[i].arrival <= time) { ready.push(i); added[i] = true; }
    };

    admit();
    while (finished < n) {
        if (ready.empty()) { time++; admit(); continue; }   // CPU idle
        int i = ready.front(); ready.pop();

        if (p[i].response == -1) p[i].response = time - p[i].arrival;
        int run = min(quantum, p[i].remaining);   // run for one quantum (or less)
        gantt += "[" + to_string(time) + "-" + to_string(time + run) + " " + p[i].name + "] ";
        time += run;
        p[i].remaining -= run;

        admit();                                  // new arrivals join BEFORE the preempted process
        if (p[i].remaining > 0) {
            ready.push(i);                        // not finished: back to the end of the queue
        } else {
            p[i].completion = time;
            p[i].turnaround = time - p[i].arrival;
            p[i].waiting    = p[i].turnaround - p[i].burst;
            finished++;
        }
    }

    cout << "Time quantum = " << quantum << "\nGantt chart: " << gantt << "\n\n";
    cout << "Process  AT  BT  CT  TAT  WT  RT\n";
    double totalTAT = 0, totalWT = 0;
    for (const Process& x : p) {
        cout << setw(5) << x.name << setw(6) << x.arrival << setw(4) << x.burst << setw(4) << x.completion
             << setw(5) << x.turnaround << setw(4) << x.waiting << setw(4) << x.response << "\n";
        totalTAT += x.turnaround;
        totalWT  += x.waiting;
    }
    cout << fixed << setprecision(2)
         << "\nAverage turnaround time = " << totalTAT / n
         << "\nAverage waiting time    = " << totalWT / n << "\n";
    return 0;
}
