// Week 13 Practical: Demand paging simulation and its performance (effective access time)
// Pages are loaded only when first referenced (pure demand paging, memory starts empty).
// When memory is full, the oldest page is replaced (FIFO) - Week 14 covers better choices.
// Compile: g++ -std=c++17 -Wall w13_demand_paging.cpp -o demand_paging
// Run:     ./demand_paging
#include <iostream>
#include <iomanip>
#include <vector>
#include <queue>
using namespace std;

int main() {
    const int PAGE_SIZE = 100;       // small pages so the numbers are easy to follow
    const int FRAMES = 3;            // physical frames given to this process

    // Logical addresses produced by the CPU
    vector<int> addresses = {0, 123, 215, 610, 102, 103, 104, 101, 611, 102, 103, 104, 101, 610, 102};

    vector<bool> inMemory(10, false);   // the valid-invalid bit of each page
    queue<int> loaded;                  // order in which pages were loaded
    int faults = 0;

    cout << "Address  Page  Result\n";
    for (int a : addresses) {
        int page = a / PAGE_SIZE;
        cout << setw(7) << a << setw(6) << page << "  ";
        if (inMemory[page]) {
            cout << "in memory\n";
            continue;
        }
        faults++;                                    // page fault: trap to the OS
        if ((int)loaded.size() == FRAMES) {          // no free frame -> replace one
            int victim = loaded.front(); loaded.pop();
            inMemory[victim] = false;
            cout << "PAGE FAULT - replace page " << victim << ", load page " << page << "\n";
        } else {
            cout << "PAGE FAULT - load page " << page << " into a free frame\n";
        }
        inMemory[page] = true;
        loaded.push(page);
    }

    double p = double(faults) / addresses.size();    // page-fault rate
    double memAccess = 200;                          // ns
    double faultService = 8000000;                   // 8 ms = 8,000,000 ns
    double eat = (1 - p) * memAccess + p * faultService;

    cout << "\nReferences = " << addresses.size() << ", page faults = " << faults << "\n";
    cout << fixed << setprecision(3) << "Page-fault rate p = " << p << "\n";
    cout << setprecision(0) << "EAT = (1 - p) x 200 ns + p x 8 ms = " << eat << " ns\n";

    // Textbook question: what p keeps the slowdown under 10%?  220 > 200 + 7,999,800 p
    cout << setprecision(7) << "For less than 10% slowdown p must be below "
         << 20.0 / 7999800.0 << " (about 1 fault in 400,000 accesses)\n";
    return 0;
}
