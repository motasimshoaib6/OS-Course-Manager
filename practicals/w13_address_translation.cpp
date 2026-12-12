// Week 13 Practical: Paging address translation with a page table and a TLB
// Logical address -> (page number p, offset d) -> frame f -> physical address f*size + d
// Compile: g++ -std=c++17 -Wall w13_address_translation.cpp -o translate
// Run:     ./translate
#include <iostream>
#include <iomanip>
#include <vector>
#include <deque>
using namespace std;

const int PAGE_SIZE = 1024;          // 1 KB pages -> offset needs 10 bits
const int NUM_PAGES = 8;             // logical address space = 8 pages = 8 KB
const int TLB_SIZE  = 2;             // a very small TLB so that misses are visible

struct PageTableEntry { int frame; bool valid; };

// Page table: page -> frame. valid = false means "not in memory" (page fault)
PageTableEntry pageTable[NUM_PAGES] = {
    {5, true}, {2, true}, {7, true}, {-1, false},
    {0, true}, {-1, false}, {3, true}, {-1, false}
};

struct TLBEntry { int page, frame; };
deque<TLBEntry> tlb;                 // replaced in FIFO order when full

int main() {
    vector<int> addresses = {100, 1500, 2100, 1600, 3500, 4200, 9000, 6200, 150};
    int hits = 0, misses = 0, faults = 0;

    cout << "Logical  Page  Offset   Result\n";
    for (int la : addresses) {
        int p = la / PAGE_SIZE;      // same as  la >> 10
        int d = la % PAGE_SIZE;      // same as  la & 1023
        cout << setw(7) << la << setw(6) << p << setw(8) << d << "   ";

        if (p >= NUM_PAGES) {        // outside the process's address space
            cout << "TRAP: invalid address (segmentation fault)\n";
            continue;
        }

        // 1. Look in the TLB first (fast, done in hardware)
        int frame = -1;
        for (const TLBEntry& e : tlb) if (e.page == p) frame = e.frame;
        if (frame != -1) {
            hits++;
            cout << "TLB hit   -> frame " << frame;
        } else {
            // 2. TLB miss: read the page table in memory
            misses++;
            if (!pageTable[p].valid) {
                faults++;
                cout << "TLB miss, valid bit 0 -> PAGE FAULT (OS loads the page from disk)\n";
                continue;
            }
            frame = pageTable[p].frame;
            if ((int)tlb.size() == TLB_SIZE) tlb.pop_front();   // make room
            tlb.push_back({p, frame});
            cout << "TLB miss  -> page table -> frame " << frame;
        }
        cout << " -> physical " << frame * PAGE_SIZE + d << "\n";
    }

    cout << "\nTLB hits = " << hits << ", TLB misses = " << misses << ", page faults = " << faults << "\n";

    // Effective memory access time (EAT) with a TLB: 20 ns TLB search, 100 ns memory access
    // TLB hit  -> 20 + 100       (TLB, then the data)
    // TLB miss -> 20 + 100 + 100 (TLB, page table in memory, then the data)
    double tlbTime = 20, memTime = 100;
    int translated = hits + misses - faults;         // translations that reached physical memory
    vector<double> ratios = { double(hits) / translated, 0.80, 0.98 };
    for (double h : ratios) {
        double eat = h * (tlbTime + memTime) + (1 - h) * (tlbTime + 2 * memTime);
        cout << fixed << setprecision(1) << "Hit ratio " << setw(5) << h * 100
             << "%  ->  EAT = " << eat << " ns\n";
    }
    return 0;
}
