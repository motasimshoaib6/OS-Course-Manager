// Week 16 Practical: Compare all 8 page-replacement algorithms
// FIFO, Optimal, LRU, Additional-Reference-Bits, Second-Chance, Enhanced Second-Chance, LFU, MFU
// Prints the number of page faults for 1..7 frames so the algorithms can be compared.
// Compile: g++ -std=c++17 -O2 -Wall w16_compare_all8.cpp -o compare
// Run:     ./compare
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
using namespace std;

struct Ref { int page; bool write; };

// Helper: position of 'page' in frames, or -1
int findPage(const vector<int>& frames, int page) {
    for (int k = 0; k < (int)frames.size(); k++) if (frames[k] == page) return k;
    return -1;
}
// Helper: first empty frame, or -1
int freeFrame(const vector<int>& frames) { return findPage(frames, -1); }

int fifo(const vector<Ref>& r, int n) {
    vector<int> fr(n, -1); int next = 0, faults = 0;
    for (const Ref& x : r)
        if (findPage(fr, x.page) == -1) { faults++; fr[next] = x.page; next = (next + 1) % n; }
    return faults;
}

int optimal(const vector<Ref>& r, int n) {
    vector<int> fr(n, -1); int faults = 0;
    for (int i = 0; i < (int)r.size(); i++) {
        if (findPage(fr, r[i].page) != -1) continue;
        faults++;
        int pos = freeFrame(fr);
        if (pos == -1) {
            int far = -1;
            for (int k = 0; k < n; k++) {
                int next = 1 << 30;
                for (int j = i + 1; j < (int)r.size(); j++) if (r[j].page == fr[k]) { next = j; break; }
                if (next > far) { far = next; pos = k; }
            }
        }
        fr[pos] = r[i].page;
    }
    return faults;
}

int lru(const vector<Ref>& r, int n) {
    vector<int> fr(n, -1), last(n, -1); int faults = 0;
    for (int t = 0; t < (int)r.size(); t++) {
        int pos = findPage(fr, r[t].page);
        if (pos == -1) {
            faults++;
            pos = freeFrame(fr);
            if (pos == -1) { pos = 0; for (int k = 1; k < n; k++) if (last[k] < last[pos]) pos = k; }
            fr[pos] = r[t].page;
        }
        last[pos] = t;
    }
    return faults;
}

int additionalRefBits(const vector<Ref>& r, int n, int interval = 2) {
    vector<int> fr(n, -1), R(n, 0), loaded(n, 0); vector<unsigned> hist(n, 0); int faults = 0;
    for (int t = 0; t < (int)r.size(); t++) {
        int pos = findPage(fr, r[t].page);
        if (pos == -1) {
            faults++;
            pos = freeFrame(fr);
            if (pos == -1) {
                pos = 0;
                for (int k = 1; k < n; k++) {
                    unsigned a = (R[k] << 8) | hist[k], b = (R[pos] << 8) | hist[pos];
                    if (a < b || (a == b && loaded[k] < loaded[pos])) pos = k;
                }
            }
            fr[pos] = r[t].page; hist[pos] = 0; loaded[pos] = t;
        }
        R[pos] = 1;
        if ((t + 1) % interval == 0)
            for (int k = 0; k < n; k++) { hist[k] = ((R[k] << 7) | (hist[k] >> 1)) & 0xFF; R[k] = 0; }
    }
    return faults;
}

int secondChance(const vector<Ref>& r, int n) {
    vector<int> fr(n, -1), R(n, 0); int hand = 0, faults = 0;
    for (const Ref& x : r) {
        int pos = findPage(fr, x.page);
        if (pos != -1) { R[pos] = 1; continue; }
        faults++;
        while (fr[hand] != -1 && R[hand] == 1) { R[hand] = 0; hand = (hand + 1) % n; }
        fr[hand] = x.page; R[hand] = 0; hand = (hand + 1) % n;
    }
    return faults;
}

int enhancedSecondChance(const vector<Ref>& r, int n) {
    vector<int> fr(n, -1), R(n, 0), M(n, 0); int hand = 0, faults = 0;
    for (const Ref& x : r) {
        int pos = findPage(fr, x.page);
        if (pos != -1) { R[pos] = 1; if (x.write) M[pos] = 1; continue; }
        faults++;
        pos = freeFrame(fr);
        while (pos == -1) {
            for (int i = 0; i < n && pos == -1; i++) { int k = (hand + i) % n; if (!R[k] && !M[k]) pos = k; }
            for (int i = 0; i < n && pos == -1; i++) { int k = (hand + i) % n; if (!R[k] && M[k]) pos = k; else R[k] = 0; }
        }
        fr[pos] = x.page; R[pos] = 0; M[pos] = x.write; hand = (pos + 1) % n;
    }
    return faults;
}

int counting(const vector<Ref>& r, int n, bool mostFrequent) {   // LFU or MFU
    vector<int> fr(n, -1), cnt(n, 0), loaded(n, 0); int faults = 0;
    for (int t = 0; t < (int)r.size(); t++) {
        int pos = findPage(fr, r[t].page);
        if (pos != -1) { cnt[pos]++; continue; }
        faults++;
        pos = freeFrame(fr);
        if (pos == -1) {
            pos = 0;
            for (int k = 1; k < n; k++) {
                bool better = mostFrequent ? cnt[k] > cnt[pos] : cnt[k] < cnt[pos];
                if (better || (cnt[k] == cnt[pos] && loaded[k] < loaded[pos])) pos = k;
            }
        }
        fr[pos] = r[t].page; cnt[pos] = 1; loaded[pos] = t;
    }
    return faults;
}

int main() {
    // Same string as Weeks 14-15 (the 'true' entries are writes, used by enhanced second chance)
    vector<int> pages = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2, 1, 2, 0, 1, 7, 0, 1};
    vector<bool> writes = {0,1,0,0,0,1,0,0,1,0,0,0,0,1,0,0,0,0,1,0};
    vector<Ref> refs;
    for (int i = 0; i < (int)pages.size(); i++) refs.push_back({pages[i], writes[i]});

    vector<string> names = {"FIFO", "Optimal", "LRU", "Add. ref. bits", "Second chance",
                            "Enhanced 2nd ch.", "LFU", "MFU"};
    cout << "Page faults for " << refs.size() << " references\n\n";
    cout << left << setw(18) << "Algorithm" << right;
    for (int f = 1; f <= 7; f++) cout << setw(5) << f << "F";
    cout << "\n" << string(60, '-') << "\n";

    for (int a = 0; a < 8; a++) {
        cout << left << setw(18) << names[a] << right;
        for (int f = 1; f <= 7; f++) {
            int faults = 0;
            switch (a) {
                case 0: faults = fifo(refs, f); break;
                case 1: faults = optimal(refs, f); break;
                case 2: faults = lru(refs, f); break;
                case 3: faults = additionalRefBits(refs, f); break;
                case 4: faults = secondChance(refs, f); break;
                case 5: faults = enhancedSecondChance(refs, f); break;
                case 6: faults = counting(refs, f, false); break;
                case 7: faults = counting(refs, f, true); break;
            }
            cout << setw(6) << faults;
        }
        cout << "\n";
    }
    cout << "\nNotes: Optimal is always the lowest. With 6 or more frames every algorithm gives\n"
            "only the 6 compulsory faults (there are only 6 different pages).\n";
    return 0;
}
