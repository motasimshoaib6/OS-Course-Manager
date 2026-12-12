// Week 1 Practical: Hello World in C++ on Linux
// Compile: g++ -std=c++17 -Wall w01_hello.cpp -o hello
// Run:     ./hello Ali
#include <iostream>
#include <string>
using namespace std;

int main(int argc, char* argv[]) {
    cout << "Hello, World! This C++ program is running on Linux." << endl;

    // argv[0] is the program name, argv[1]... are the words typed after it
    cout << "Program name: " << argv[0] << endl;
    cout << "Number of arguments: " << argc - 1 << endl;

    string name = (argc > 1) ? argv[1] : "Student";
    cout << "Welcome to Operating Systems, " << name << "!" << endl;

    return 0;   // 0 tells the operating system: finished successfully
}
