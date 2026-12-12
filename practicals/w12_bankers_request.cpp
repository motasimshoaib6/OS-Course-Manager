// Week 12 Practical: Banker's algorithm - RESOURCE-REQUEST algorithm
// Grant a request only if the system stays in a safe state afterwards.
// Compile: g++ -std=c++17 -Wall w12_bankers_request.cpp -o bankers_request
// Run:     ./bankers_request
#include <iostream>
#include <vector>
using namespace std;

const int N = 5, M = 3;
int available[M]     = {3, 3, 2};
int maximum[N][M]    = { {7,5,3}, {3,2,2}, {9,0,2}, {2,2,2}, {4,3,3} };
int allocation[N][M] = { {0,1,0}, {2,0,0}, {3,0,2}, {2,1,1}, {0,0,2} };
int need[N][M];

// Safety algorithm: returns true if a safe sequence exists (and fills it)
bool isSafe(vector<int>& sequence) {
    int work[M];
    bool finish[N] = {false};
    for (int j = 0; j < M; j++) work[j] = available[j];
    sequence.clear();
    for (bool found = true; found; ) {
        found = false;
        for (int i = 0; i < N; i++) {
            if (finish[i]) continue;
            bool ok = true;
            for (int j = 0; j < M; j++) if (need[i][j] > work[j]) ok = false;
            if (ok) {
                for (int j = 0; j < M; j++) work[j] += allocation[i][j];
                finish[i] = true;
                sequence.push_back(i);
                found = true;
            }
        }
    }
    return (int)sequence.size() == N;
}

void request(int p, const int req[M]) {
    cout << "P" << p << " requests (" << req[0] << "," << req[1] << "," << req[2] << "): ";

    // Step 1: Request <= Need, otherwise the process broke its maximum claim
    for (int j = 0; j < M; j++)
        if (req[j] > need[p][j]) { cout << "ERROR - exceeds its maximum claim.\n"; return; }

    // Step 2: Request <= Available, otherwise the process must wait
    for (int j = 0; j < M; j++)
        if (req[j] > available[j]) { cout << "must WAIT - resources not available.\n"; return; }

    // Step 3: pretend to allocate
    for (int j = 0; j < M; j++) {
        available[j]     -= req[j];
        allocation[p][j] += req[j];
        need[p][j]       -= req[j];
    }

    // Step 4: keep the allocation only if the new state is safe
    vector<int> seq;
    if (isSafe(seq)) {
        cout << "GRANTED. New safe sequence: < ";
        for (int i : seq) cout << "P" << i << " ";
        cout << ">  Available now " << available[0] << " " << available[1] << " " << available[2] << "\n";
    } else {
        for (int j = 0; j < M; j++) {          // roll back to the old state
            available[j]     += req[j];
            allocation[p][j] -= req[j];
            need[p][j]       += req[j];
        }
        cout << "DENIED - the state would be UNSAFE. P" << p << " must wait.\n";
    }
}

int main() {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++) need[i][j] = maximum[i][j] - allocation[i][j];

    int r1[M] = {1, 0, 2};  request(1, r1);   // textbook: can be granted
    int r2[M] = {3, 3, 0};  request(4, r2);   // not enough available
    int r3[M] = {0, 2, 0};  request(0, r3);   // available, but leads to an unsafe state
    int r4[M] = {1, 0, 0};  request(3, r4);   // P3's Need is (0,1,1): asking for more is an error
    return 0;
}
