// Week 14 Practical: Optimal (OPT / MIN) page replacement
// Replace the page that will NOT be used for the LONGEST time in the future.
// Gives the lowest possible number of faults, but needs the future -> used as a benchmark.
// Compile: g++ -std=c++17 -Wall w14_optimal.cpp -o optimal
// Run:     ./optimal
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
    vector<int> frames;
    int faults = 0;

    cout << " Ref  | Frames      | Result\n";
    for (int i = 0; i < (int)refs.size(); i++) {
        int page = refs[i];
        bool hit = false;
        for (int f : frames) if (f == page) hit = true;
        int victim = -1;

        if (!hit) {
            faults++;
            if ((int)frames.size() < FRAMES) {
                frames.push_back(page);                  // free frame available
            } else {
                // For each page in memory, find when it is used next
                int replaceIndex = 0, farthest = -1;
                for (int k = 0; k < FRAMES; k++) {
                    int nextUse = 1000000;               // "never used again"
                    for (int j = i + 1; j < (int)refs.size(); j++)
                        if (refs[j] == frames[k]) { nextUse = j; break; }
                    if (nextUse > farthest) { farthest = nextUse; replaceIndex = k; }
                }
                victim = frames[replaceIndex];
                frames[replaceIndex] = page;
            }
        }
        vector<int> shown = frames;
        shown.resize(FRAMES, -1);
        printRow(page, shown, !hit, victim);
    }
    cout << "\nOptimal page faults = " << faults << " (no algorithm can do better)\n";
    return 0;
}
