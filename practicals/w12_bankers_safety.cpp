// Week 12 Practical: Banker's algorithm - SAFETY algorithm (deadlock avoidance)
// Example from Silberschatz: 5 processes, resource types A=10, B=5, C=7
// Compile: g++ -std=c++17 -Wall w12_bankers_safety.cpp -o bankers_safety
// Run:     ./bankers_safety
#include <iostream>
#include <iomanip>
#include <vector>
using namespace std;

const int N = 5;   // processes P0..P4
const int M = 3;   // resource types A, B, C

int available[M]     = {3, 3, 2};
int maximum[N][M]    = { {7,5,3}, {3,2,2}, {9,0,2}, {2,2,2}, {4,3,3} };
int allocation[N][M] = { {0,1,0}, {2,0,0}, {3,0,2}, {2,1,1}, {0,0,2} };
int need[N][M];

void printVector(const int v[M]) {
    for (int j = 0; j < M; j++) cout << v[j] << " ";
}

int main() {
    // Step 1: Need = Max - Allocation
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++)
            need[i][j] = maximum[i][j] - allocation[i][j];

    cout << "Process  Allocation  Max     Need\n";
    for (int i = 0; i < N; i++) {
        cout << "  P" << i << "     ";
        printVector(allocation[i]); cout << "     ";
        printVector(maximum[i]);    cout << "  ";
        printVector(need[i]);       cout << "\n";
    }
    cout << "Available = "; printVector(available); cout << "\n\n";

    // Step 2: Work = Available, Finish[i] = false
    int work[M];
    for (int j = 0; j < M; j++) work[j] = available[j];
    bool finish[N] = {false};
    vector<int> sequence;

    // Step 3: repeatedly find a process with Finish == false and Need <= Work
    bool found = true;
    while (found) {
        found = false;
        for (int i = 0; i < N; i++) {
            if (finish[i]) continue;
            bool canRun = true;
            for (int j = 0; j < M; j++)
                if (need[i][j] > work[j]) { canRun = false; break; }
            if (canRun) {
                // Step 4: pretend Pi finishes and returns its resources
                for (int j = 0; j < M; j++) work[j] += allocation[i][j];
                finish[i] = true;
                sequence.push_back(i);
                found = true;
                cout << "P" << i << " can finish. Work becomes "; printVector(work); cout << "\n";
            }
        }
    }

    // Step 5: safe only if every process could finish
    bool safe = (int)sequence.size() == N;
    if (safe) {
        cout << "\nSystem is in a SAFE state. Safe sequence: < ";
        for (int i : sequence) cout << "P" << i << " ";
        cout << ">\n";
    } else {
        cout << "\nSystem is NOT safe (deadlock possible).\n";
    }
    return 0;
}
