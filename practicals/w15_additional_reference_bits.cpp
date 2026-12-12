// Week 15 Practical: LRU approximation - Additional-Reference-Bits algorithm (Aging)
// Each page keeps an 8-bit history byte. At every timer interrupt the OS shifts the
// reference bit into the left end of the byte. Smallest byte = least recently used.
// Compile: g++ -std=c++17 -Wall w15_additional_reference_bits.cpp -o arb
// Run:     ./arb
#include <iostream>
#include <iomanip>
#include <vector>
using namespace std;

struct Frame {
    int page = -1;
    int refBit = 0;              // set by hardware on every access
    unsigned history = 0;        // 8-bit shift register (0..255)
    int loadedAt = 0;            // used only to break ties (oldest first)
};

string bits(unsigned v) {        // shows the history byte as 8 binary digits
    string s;
    for (int b = 7; b >= 0; b--) s += ((v >> b) & 1) ? '1' : '0';
    return s;
}

int main() {
    vector<int> refs = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2, 1, 2, 0, 1, 7, 0, 1};
    const int FRAMES = 3;
    const int INTERVAL = 2;      // timer interrupt after every 2 references

    vector<Frame> f(FRAMES);
    int faults = 0;

    cout << " Ref  | Frames (page:history byte)             | Result\n";
    for (int t = 0; t < (int)refs.size(); t++) {
        int page = refs[t];
        int pos = -1;
        for (int k = 0; k < FRAMES; k++) if (f[k].page == page) pos = k;
        int victim = -1;
        bool fault = (pos == -1);

        if (fault) {
            faults++;
            pos = 0;
            for (int k = 0; k < FRAMES; k++) {
                if (f[k].page == -1) { pos = k; break; }        // free frame
                // The current reference bit is the newest information, so it is put in front of
                // the history byte: key = R bit followed by the 8 history bits (9 bits in total).
                // Smallest key = least recently used. Tie -> the page that was loaded first.
                unsigned keyK   = (f[k].refBit << 8) | f[k].history;
                unsigned keyPos = (f[pos].refBit << 8) | f[pos].history;
                if (keyK < keyPos || (keyK == keyPos && f[k].loadedAt < f[pos].loadedAt))
                    pos = k;
            }
            victim = f[pos].page;
            f[pos].page = page;
            f[pos].history = 0;
            f[pos].loadedAt = t;
        }
        f[pos].refBit = 1;                                       // the page was just used

        if ((t + 1) % INTERVAL == 0)                             // timer interrupt
            for (Frame& x : f) {
                x.history = ((x.refBit << 7) | (x.history >> 1)) & 0xFF;
                x.refBit = 0;
            }

        cout << setw(4) << page << "  |";
        for (const Frame& x : f) {
            if (x.page == -1) cout << setw(7) << "-" << "      ";
            else cout << setw(3) << x.page << ":" << bits(x.history) << " ";
        }
        cout << " | " << (fault ? "Fault" : "Hit");
        if (victim != -1) cout << " (replaced " << victim << ")";
        cout << "\n";
    }
    cout << "\nAdditional-reference-bits page faults = " << faults << "\n";
    return 0;
}
