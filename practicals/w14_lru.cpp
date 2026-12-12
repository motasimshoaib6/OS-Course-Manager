// Week 14 Practical: LRU (Least Recently Used) page replacement
// Replace the page that has NOT been used for the LONGEST time in the past.
// Implementation: "counter" method - remember the time of each page's last use.
// Compile: g++ -std=c++17 -Wall w14_lru.cpp -o lru
// Run:     ./lru
#include <iostream>
#include <iomanip>
#include <vector>
using namespace std;

// Prints one row: the page referenced, the frames after it, and Hit / Fault
void printRow(int ref, const vector<int>& frames, bool fault, int victim) {
    cout << setw(4) << ref << "  |";
    for (int f : frames) {
        if (f == -1) cout << "  -"; else cout << setw(3) << f;
    }
    cout << "  | " << (fault ? "Fault" : "Hit");
    if (victim != -1) cout << " (replaced " << victim << ")";
    cout << "\n";
}

int main() {
    // Reference string and number of frames (Silberschatz textbook example)
    vector<int> refs = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2, 1, 2, 0, 1, 7, 0, 1};
    const int FRAMES = 3;
    vector<int> frames(FRAMES, -1);
    vector<int> lastUsed(FRAMES, -1);     // time of last reference for each frame
    int faults = 0;

    cout << " Ref  | Frames      | Result\n";
    for (int time = 0; time < (int)refs.size(); time++) {
        int page = refs[time];
        int pos = -1;
        for (int k = 0; k < FRAMES; k++) if (frames[k] == page) pos = k;
        int victim = -1;
        bool fault = (pos == -1);

        if (fault) {                                  // page fault
            faults++;
            // choose an empty frame, otherwise the least recently used one
            int lru = 0;
            for (int k = 0; k < FRAMES; k++) {
                if (frames[k] == -1) { lru = k; break; }
                if (lastUsed[k] < lastUsed[lru]) lru = k;
            }
            victim = frames[lru];
            frames[lru] = page;
            pos = lru;
        }
        lastUsed[pos] = time;                         // update on EVERY reference (hit or fault)
        printRow(page, frames, fault, victim);
    }
    cout << "\nLRU page faults = " << faults << "\n";
    return 0;
}
