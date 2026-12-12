// Week 5 Practical: Multithreaded array sum (data parallelism)
// Compile: g++ -std=c++17 -O2 -Wall -pthread w05_parallel_sum.cpp -o psum
// Run:     ./psum
#include <iostream>
#include <thread>
#include <vector>
#include <numeric>
#include <chrono>
using namespace std;

int main() {
    const int N = 10000000;            // 10 million numbers
    const int T = 4;                   // number of threads
    vector<int> data(N);
    iota(data.begin(), data.end(), 1); // fills 1, 2, 3, ..., N

    vector<long long> partial(T, 0);   // each thread writes only its own slot
    vector<thread> pool;

    auto start = chrono::steady_clock::now();
    for (int t = 0; t < T; t++) {
        pool.emplace_back([&, t] {
            int from = t * (N / T);
            int to   = (t == T - 1) ? N : from + N / T;
            long long s = 0;
            for (int i = from; i < to; i++) s += data[i];
            partial[t] = s;
        });
    }
    for (thread& th : pool) th.join();
    auto end = chrono::steady_clock::now();

    long long total = accumulate(partial.begin(), partial.end(), 0LL);
    for (int t = 0; t < T; t++)
        cout << "Thread " << t << " partial sum = " << partial[t] << endl;
    cout << "Total    = " << total << endl;
    cout << "Expected = " << (long long)N * (N + 1) / 2 << endl;
    cout << "Time     = " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << " ms" << endl;
    return 0;
}
