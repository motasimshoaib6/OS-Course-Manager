// Week 15 Practical: Enhanced Second-Chance page replacement (reference bit R, modify bit M)
// Classes:  (0,0) best victim  <  (0,1)  <  (1,0)  <  (1,1) worst victim
// A modified page (M=1) must be written to disk before it is replaced, so it is avoided.
// Compile: g++ -std=c++17 -Wall w15_enhanced_second_chance.cpp -o enhanced
// Run:     ./enhanced
#include <iostream>
#include <iomanip>
#include <vector>
using namespace std;

struct Ref { int page; bool write; };

int main() {
    // 'true' marks a WRITE reference (sets the modify bit)
    vector<Ref> refs = { {7,false},{0,true},{1,false},{2,false},{0,false},{3,true},{0,false},{4,false},
                         {2,true},{3,false},{0,false},{3,false},{2,false},{1,true},{2,false},{0,false},
                         {1,false},{7,false},{0,true},{1,false} };
    const int FRAMES = 3;
    vector<int> page(FRAMES, -1), R(FRAMES, 0), M(FRAMES, 0);
    int hand = 0, faults = 0;

    cout << " Ref   | Frames  page(R,M)          | Result\n";
    for (const Ref& r : refs) {
        int pos = -1;
        for (int k = 0; k < FRAMES; k++) if (page[k] == r.page) pos = k;
        int victim = -1;
        bool fault = (pos == -1);

        if (!fault) {                                     // hit
            R[pos] = 1;
            if (r.write) M[pos] = 1;
        } else {
            faults++;
            int empty = -1;
            for (int k = 0; k < FRAMES; k++) if (page[k] == -1) { empty = k; break; }
            if (empty != -1) {
                pos = empty;
            } else {
                while (pos == -1) {
                    // Pass 1: look for (0,0) without changing any bit
                    for (int i = 0; i < FRAMES && pos == -1; i++) {
                        int k = (hand + i) % FRAMES;
                        if (R[k] == 0 && M[k] == 0) pos = k;
                    }
                    // Pass 2: look for (0,1), clearing R bits on the way
                    for (int i = 0; i < FRAMES && pos == -1; i++) {
                        int k = (hand + i) % FRAMES;
                        if (R[k] == 0 && M[k] == 1) pos = k;
                        else R[k] = 0;
                    }
                    // nothing found -> all R bits are now 0, repeat passes 1 and 2
                }
                victim = page[pos];
                if (M[pos]) cout << "        (page " << victim << " is dirty: written to disk first)\n";
            }
            page[pos] = r.page;
            R[pos] = 0;                                   // same convention as second chance
            M[pos] = r.write ? 1 : 0;
            hand = (pos + 1) % FRAMES;
        }

        cout << setw(4) << r.page << (r.write ? "w" : " ") << "  |";
        for (int k = 0; k < FRAMES; k++) {
            if (page[k] == -1) cout << "     -    ";
            else cout << setw(4) << page[k] << "(" << R[k] << "," << M[k] << ")";
        }
        cout << "  | " << (fault ? "Fault" : "Hit");
        if (victim != -1) cout << " (replaced " << victim << ")";
        cout << "\n";
    }
    cout << "\nEnhanced second-chance page faults = " << faults << "\n";
    return 0;
}
