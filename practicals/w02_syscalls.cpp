// Week 2 Practical: Calling Operating System system calls from C++
// System calls used: write, getpid, open, read, lseek, close, unlink
// Compile: g++ -std=c++17 -Wall w02_syscalls.cpp -o syscalls
// Run:     ./syscalls        (Linux / WSL)
#include <iostream>
#include <cstring>
#include <unistd.h>    // write, read, close, getpid, lseek, unlink
#include <fcntl.h>     // open and its flags
using namespace std;

int main() {
    // 1. write() directly to file descriptor 1 (standard output)
    const char* msg = "1. Printed with the write() system call\n";
    if (write(1, msg, strlen(msg)) < 0) perror("write");

    // 2. getpid() asks the kernel for this process's ID
    cout << "2. My process ID is " << getpid() << endl;

    // 3. open() creates a file and returns a file descriptor
    int fd = open("demo.txt", O_CREAT | O_RDWR | O_TRUNC, 0644);
    if (fd < 0) { perror("open"); return 1; }
    cout << "3. open() returned file descriptor " << fd << endl;

    // 4. write() text into the file
    const char* text = "Operating Systems - system calls demo";
    ssize_t written = write(fd, text, strlen(text));
    cout << "4. write() stored " << written << " bytes in demo.txt" << endl;

    // 5. lseek() moves back to the start, read() reads it again
    lseek(fd, 0, SEEK_SET);
    char buffer[100] = {0};
    ssize_t got = read(fd, buffer, sizeof(buffer) - 1);
    cout << "5. read() got " << got << " bytes: \"" << buffer << "\"" << endl;

    // 6. close() releases the descriptor, unlink() deletes the file
    close(fd);
    unlink("demo.txt");
    cout << "6. File closed and deleted" << endl;
    return 0;
}
