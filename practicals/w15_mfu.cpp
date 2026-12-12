// Week 15 Practical: MFU page replacement (counting-based)
// Replace the page with the LARGEST reference count.
// Idea: a page with a small count was probably just brought in and has yet to be used.
// A page's count starts at 1 when it is loaded and is lost when it is replaced.
// Ties are broken FIFO: the page that was loaded first is replaced.
// Compile: g++ -std=c++17 -Wall w15_mfu.cpp -o mfu
// Run:     ./mfu
#include <iostream>
#include <iomanip>
#include <vector>
using namespace std;

int main() {
    vector<int> refs = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2, 1, 2, 0, 1, 7, 0, 1};
    const int FRAMES = 3;

    vector<int> page(FRAMES, -1), count(FRAMES, 0), loadedAt(FRAMES, 0);
    int faults = 0;

    cout << " Ref  | Frames  page(count)      | Result\n";
    for (int t = 0; t < (int)refs.size(); t++) {
        int p = refs[t];
        int pos = -1;
        for (int k = 0; k < FRAMES; k++) if (page[k] == p) pos = k;
        int victim = -1;
        bool fault = (pos == -1);

        if (!fault) {
            count[pos]++;                                 // hit: one more use
        } else {
            faults++;
            pos = -1;
            for (int k = 0; k < FRAMES; k++) if (page[k] == -1) { pos = k; break; }   // free frame?
            if (pos == -1) {
                pos = 0;
                for (int k = 1; k < FRAMES; k++)
                    if (count[k] > count[pos] ||
                       (count[k] == count[pos] && loadedAt[k] < loadedAt[pos]))
                        pos = k;
                victim = page[pos];
            }
            page[pos] = p;
            count[pos] = 1;
            loadedAt[pos] = t;
        }

        cout << setw(4) << p << "  |";
        for (int k = 0; k < FRAMES; k++) {
            if (page[k] == -1) cout << "    -    ";
            else cout << setw(4) << page[k] << "(" << count[k] << ")  ";
        }
        cout << " | " << (fault ? "Fault" : "Hit");
        if (victim != -1) cout << " (replaced " << victim << ")";
        cout << "\n";
    }
    cout << "\nMFU page faults = " << faults << "\n";
    return 0;
}
