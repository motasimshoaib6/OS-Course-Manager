// Week 15 Practical: Second-Chance (Clock) page replacement
// FIFO order in a circular list + one reference bit per page.
// Victim search: if the page under the clock hand has bit 1, clear it (second chance) and move on;
// the first page found with bit 0 is replaced.
// Convention used here: a newly loaded page gets reference bit 0; a hit sets it to 1.
// Compile: g++ -std=c++17 -Wall w15_second_chance.cpp -o second_chance
// Run:     ./second_chance
#include <iostream>
#include <iomanip>
#include <vector>
using namespace std;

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
    vector<int> refs = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2, 1, 2, 0, 1, 7, 0, 1};
    const int FRAMES = 3;
    vector<int> frames(FRAMES, -1);
    vector<int> refBit(FRAMES, 0);
    int hand = 0;                    // the clock hand: next frame to examine
    int faults = 0;

    cout << " Ref  | Frames      | Result\n";
    for (int page : refs) {
        int pos = -1;
        for (int k = 0; k < FRAMES; k++) if (frames[k] == page) pos = k;
        int victim = -1;

        if (pos != -1) {
            refBit[pos] = 1;                         // hit: give the page a second chance later
        } else {
            faults++;
            while (frames[hand] != -1 && refBit[hand] == 1) {
                refBit[hand] = 0;                    // second chance used up
                hand = (hand + 1) % FRAMES;
            }
            victim = frames[hand];                   // -1 if the frame was empty
            frames[hand] = page;
            refBit[hand] = 0;
            hand = (hand + 1) % FRAMES;              // hand moves past the new page
        }
        printRow(page, frames, pos == -1, victim);
    }
    cout << "\nSecond-chance (clock) page faults = " << faults << "\n";
    return 0;
}
