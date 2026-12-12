// Week 5 Practical: POSIX threads (pthread) - create, pass data, return a result
// Compile: g++ -std=c++17 -Wall -pthread w05_pthread.cpp -o pthread_demo
// Run:     ./pthread_demo     (Linux / WSL)
#include <iostream>
#include <pthread.h>
using namespace std;

struct Job {
    int id;
    int n;            // input: find 1 + 2 + ... + n
    long long sum;    // output: filled in by the thread
};

void* sumUpTo(void* arg) {
    Job* job = static_cast<Job*>(arg);
    job->sum = 0;
    for (int i = 1; i <= job->n; i++) job->sum += i;
    return nullptr;
}

int main() {
    const int T = 3;
    pthread_t tid[T];
    Job jobs[T] = { {1, 100, 0}, {2, 1000, 0}, {3, 10000, 0} };

    for (int i = 0; i < T; i++)
        pthread_create(&tid[i], nullptr, sumUpTo, &jobs[i]);   // start thread i

    for (int i = 0; i < T; i++)
        pthread_join(tid[i], nullptr);                         // wait for thread i

    for (int i = 0; i < T; i++)
        cout << "Thread " << jobs[i].id << ": sum of 1.." << jobs[i].n
             << " = " << jobs[i].sum << endl;
    return 0;
}
