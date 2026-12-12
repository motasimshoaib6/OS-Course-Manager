// Week 14 Practical: FIFO page replacement (+ Belady's anomaly)
// Replace the page that has been in memory the LONGEST.
// Compile: g++ -std=c++17 -Wall w14_fifo.cpp -o fifo
// Run:     ./fifo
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

int fifo(const vector<int>& refs, int FRAMES, bool show) {
    vector<int> frames(FRAMES, -1);   // -1 = empty frame
    int next = 0;                     // index of the oldest page = next victim (circular)
    int faults = 0;
    if (show) cout << " Ref  | Frames      | Result\n";
    for (int page : refs) {
        bool hit = false;
        for (int f : frames) if (f == page) hit = true;
        int victim = -1;
        if (!hit) {
            faults++;
            victim = frames[next];            // -1 while frames are still empty
            frames[next] = page;              // new page takes the oldest page's frame
            next = (next + 1) % FRAMES;       // the next oldest page
        }
        if (show) printRow(page, frames, !hit, victim);
    }
    return faults;
}

int main() {
    // Reference string and number of frames (Silberschatz textbook example)
    vector<int> refs = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2, 1, 2, 0, 1, 7, 0, 1};
    const int FRAMES = 3;
    int faults = fifo(refs, FRAMES, true);
    cout << "\nFIFO page faults = " << faults << " out of " << refs.size() << " references\n";

    // Belady's anomaly: with FIFO, MORE frames can give MORE page faults
    vector<int> b = {1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5};
    cout << "\nBelady's anomaly, string 1 2 3 4 1 2 5 1 2 3 4 5:\n";
    cout << "  3 frames -> " << fifo(b, 3, false) << " faults\n";
    cout << "  4 frames -> " << fifo(b, 4, false) << " faults  (more frames, more faults!)\n";
    return 0;
}
