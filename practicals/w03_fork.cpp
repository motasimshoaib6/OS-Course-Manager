// Week 3 Practical: Creating a process with fork(), getpid() and getppid()
// Compile: g++ -std=c++17 -Wall w03_fork.cpp -o fork_demo
// Run:     ./fork_demo        (Linux / WSL)
#include <iostream>
#include <unistd.h>      // fork, getpid, getppid
#include <sys/wait.h>    // wait
using namespace std;

int main() {
    int x = 10;
    cout << "Before fork: PID = " << getpid() << ", x = " << x << endl;

    pid_t pid = fork();   // one process goes in, two processes come out

    if (pid < 0) {                       // fork failed
        perror("fork");
        return 1;
    }
    else if (pid == 0) {                 // CHILD: fork() returned 0
        x = x + 5;
        cout << "Child : PID = " << getpid() << ", parent PID = " << getppid()
             << ", x = " << x << endl;
    }
    else {                               // PARENT: fork() returned the child's PID
        wait(nullptr);                   // let the child finish first
        x = x - 5;
        cout << "Parent: PID = " << getpid() << ", child PID = " << pid
             << ", x = " << x << endl;
    }
    return 0;
}
