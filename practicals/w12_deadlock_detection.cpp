// Week 12 Practical: Deadlock DETECTION algorithm (several instances of each resource)
// Like the safety algorithm, but uses the current Request matrix instead of Need.
// Example from Silberschatz: A=7, B=2, C=6 instances
// Compile: g++ -std=c++17 -Wall w12_deadlock_detection.cpp -o detection
// Run:     ./detection
#include <iostream>
#include <vector>
using namespace std;

const int N = 5, M = 3;

void detect(int available[M], int allocation[N][M], int request[N][M]) {
    int work[M];
    bool finish[N];
    for (int j = 0; j < M; j++) work[j] = available[j];
    for (int i = 0; i < N; i++) {                 // a process holding nothing cannot be deadlocked
        finish[i] = true;
        for (int j = 0; j < M; j++) if (allocation[i][j] != 0) finish[i] = false;
    }

    vector<int> order;
    for (bool found = true; found; ) {
        found = false;
        for (int i = 0; i < N; i++) {
            if (finish[i]) continue;
            bool ok = true;
            for (int j = 0; j < M; j++) if (request[i][j] > work[j]) ok = false;
            if (ok) {                              // optimistic: Pi finishes and releases everything
                for (int j = 0; j < M; j++) work[j] += allocation[i][j];
                finish[i] = true;
                order.push_back(i);
                found = true;
            }
        }
    }

    bool deadlock = false;
    for (int i = 0; i < N; i++) if (!finish[i]) deadlock = true;
    if (!deadlock) {
        cout << "  No deadlock. Processes can finish in order: ";
        for (int i : order) cout << "P" << i << " ";
        cout << "\n";
    } else {
        cout << "  DEADLOCK! Deadlocked processes: ";
        for (int i = 0; i < N; i++) if (!finish[i]) cout << "P" << i << " ";
        cout << "\n";
    }
}

int main() {
    int available[M]     = {0, 0, 0};
    int allocation[N][M] = { {0,1,0}, {2,0,0}, {3,0,3}, {2,1,1}, {0,0,2} };
    int request[N][M]    = { {0,0,0}, {2,0,2}, {0,0,0}, {1,0,0}, {0,0,2} };

    cout << "Case 1 (textbook snapshot):\n";
    detect(available, allocation, request);

    cout << "Case 2 (P2 now requests one more C):\n";
    request[2][2] = 1;
    detect(available, allocation, request);
    return 0;
}
