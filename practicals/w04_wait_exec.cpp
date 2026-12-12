// Week 4 Practical: wait(), sleep() and exec() with several child processes
// Compile: g++ -std=c++17 -Wall w04_wait_exec.cpp -o wait_exec
// Run:     ./wait_exec        (Linux / WSL)
#include <iostream>
#include <cstdlib>       // exit
#include <unistd.h>      // fork, getpid, sleep, execlp
#include <sys/wait.h>    // wait, waitpid, WIFEXITED, WEXITSTATUS
using namespace std;

int main() {
    cout << "Parent PID = " << getpid() << endl;

    // Part 1: two children that work (sleep) and return an exit status
    for (int i = 1; i <= 2; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            cout << "  Child " << i << " (PID " << getpid() << ") working for " << i << " s" << endl;
            sleep(i);
            exit(i * 10);                // exit status goes back to the parent
        }
    }
    for (int i = 1; i <= 2; i++) {
        int status;
        pid_t done = wait(&status);      // blocks until any child ends
        if (WIFEXITED(status))
            cout << "Parent: child " << done << " ended with status " << WEXITSTATUS(status) << endl;
    }

    // Part 2: child replaces itself with another program using exec
    pid_t pid = fork();
    if (pid == 0) {
        execlp("ls", "ls", "-l", (char*)nullptr);   // only returns if it fails
        perror("execlp");
        exit(1);
    }
    waitpid(pid, nullptr, 0);
    cout << "Parent: the 'ls -l' child has finished" << endl;
    return 0;
}
