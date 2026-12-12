// Week 8 Practical: SRTF (Shortest Remaining Time First) = preemptive SJF
// Compile: g++ -std=c++17 -Wall w08_srtf.cpp -o srtf
// Run:     ./srtf
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
using namespace std;

struct Process {
    string name;
    int arrival, burst;
    int remaining = 0, completion = 0, turnaround = 0, waiting = 0;
};

int main() {
    vector<Process> p = { {"P1", 0, 5}, {"P2", 1, 3}, {"P3", 2, 8}, {"P4", 3, 6} };
    int n = p.size(), finished = 0, time = 0, last = -2;
    for (Process& x : p) x.remaining = x.burst;
    string gantt;

    // Simulate one time unit at a time, so a new short job can preempt the running one
    while (finished < n) {
        int pick = -1;
        for (int i = 0; i < n; i++) {
            if (p[i].remaining == 0 || p[i].arrival > time) continue;
            if (pick == -1 || p[i].remaining < p[pick].remaining ||
                (p[i].remaining == p[pick].remaining && p[i].arrival < p[pick].arrival))
                pick = i;
        }
        if (pick != last) {                        // a context switch happened: record it
            gantt += "(" + to_string(time) + ")" + (pick == -1 ? "idle" : p[pick].name) + " ";
            last = pick;
        }
        time++;
        if (pick == -1) continue;                  // CPU idle this time unit

        p[pick].remaining--;
        if (p[pick].remaining == 0) {
            p[pick].completion = time;
            p[pick].turnaround = time - p[pick].arrival;
            p[pick].waiting    = p[pick].turnaround - p[pick].burst;
            finished++;
        }
    }
    gantt += "(" + to_string(time) + ")";

    cout << "Gantt chart (start time)process: " << gantt << "\n\n";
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
