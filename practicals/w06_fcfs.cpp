// Week 6 Practical: FCFS (First Come First Served) CPU scheduling - non-preemptive
// Compile: g++ -std=c++17 -Wall w06_fcfs.cpp -o fcfs
// Run:     ./fcfs
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Process {
    string name;
    int arrival, burst;
    int start = 0, completion = 0, turnaround = 0, waiting = 0;
};

int main() {
    // Change these values to try your own example
    vector<Process> p = { {"P1", 0, 5}, {"P2", 1, 3}, {"P3", 2, 8}, {"P4", 3, 6} };

    // 1. FCFS = serve processes in order of arrival time
    stable_sort(p.begin(), p.end(),
                [](const Process& a, const Process& b) { return a.arrival < b.arrival; });

    // 2. Run each process to completion, one after another
    int time = 0;
    string gantt = "|", timeline = "0";
    for (Process& x : p) {
        if (time < x.arrival) {                    // CPU idle until the process arrives
            gantt += " idle |";
            time = x.arrival;
            timeline += string(7 - to_string(time).size(), ' ') + to_string(time);
        }
        x.start = time;
        time += x.burst;
        x.completion = time;
        x.turnaround = x.completion - x.arrival;   // TAT = CT - AT
        x.waiting    = x.turnaround - x.burst;     // WT  = TAT - BT
        gantt += "  " + x.name + "  |";
        timeline += string(7 - to_string(time).size(), ' ') + to_string(time);
    }

    // 3. Print the Gantt chart and the result table
    cout << "Gantt chart:\n" << gantt << "\n" << timeline << "\n\n";
    cout << "Process  AT  BT  CT  TAT  WT\n";
    double totalTAT = 0, totalWT = 0;
    for (const Process& x : p) {
        cout << setw(5) << x.name << setw(6) << x.arrival << setw(4) << x.burst
             << setw(4) << x.completion << setw(5) << x.turnaround << setw(4) << x.waiting << "\n";
        totalTAT += x.turnaround;
        totalWT  += x.waiting;
    }
    cout << fixed << setprecision(2)
         << "\nAverage turnaround time = " << totalTAT / p.size()
         << "\nAverage waiting time    = " << totalWT / p.size() << "\n";
    return 0;
}
