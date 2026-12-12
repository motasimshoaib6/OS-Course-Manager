// Week 16 Practical: Thrashing and the working-set model
// Working set WS(t) = the set of different pages used in the last DELTA references.
// If the total demand D = sum of all working-set sizes is greater than the number of
// frames m, the system will thrash -> the OS should suspend (swap out) a process.
// Compile: g++ -std=c++17 -Wall w16_working_set.cpp -o working_set
// Run:     ./working_set
#include <iostream>
#include <vector>
#include <set>
#include <string>
using namespace std;

set<int> workingSet(const vector<int>& refs, int t, int delta) {
    set<int> ws;
    for (int i = max(0, t - delta + 1); i <= t; i++) ws.insert(refs[i]);   // window of DELTA references
    return ws;
}

string show(const set<int>& s) {
    string out = "{";
    for (int p : s) out += (out.size() > 1 ? "," : "") + to_string(p);
    return out + "}";
}

int main() {
    // Reference string from Silberschatz (working-set figure), DELTA = 10
    vector<int> refs = {2,6,1,5,7,7,7,7,5,1, 6,2,3,4,1,2,3,4,4,4, 3,4,3,4,4,4,1,3,2,3, 4,4,4,3,4,4,4};
    const int DELTA = 10;

    // Part 1: working set at two moments in time
    for (int t : {9, 25}) {
        set<int> ws = workingSet(refs, t, DELTA);
        cout << "At t" << t + 1 << ": WS = " << show(ws) << ", WSS = " << ws.size() << "\n";
    }

    // Part 2: working-set size over time (locality changes)
    cout << "\nWSS over time: ";
    for (int t = DELTA - 1; t < (int)refs.size(); t++) cout << workingSet(refs, t, DELTA).size() << " ";
    cout << "\n";

    // Part 3: thrashing check for several processes
    vector<int> wss = {5, 4, 3, 6};          // current WSS of processes A, B, C, D
    int frames = 16;                          // m = total free frames
    int D = 0;
    cout << "\nProcesses' working-set sizes: ";
    for (int i = 0; i < (int)wss.size(); i++) { cout << char('A' + i) << "=" << wss[i] << " "; D += wss[i]; }
    cout << "\nTotal demand D = " << D << ", available frames m = " << frames << "\n";
    while (D > frames) {
        cout << "D > m -> THRASHING. Suspend process " << char('A' + wss.size() - 1)
             << " and free its " << wss.back() << " frames.\n";
        D -= wss.back();
        wss.pop_back();
    }
    cout << "D = " << D << " <= m = " << frames << " -> no thrashing; "
         << wss.size() << " processes keep running.\n";
    return 0;
}
