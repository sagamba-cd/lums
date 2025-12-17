#include <iostream>
#include <fstream>
using namespace std;

int main () {
  ofstream filestream("testout.txt"); // Create and open file
  if (filestream.is_open()) {
    filestream << "Welcome to CSE.\n";  // Write line 1
    filestream << "C++ Course.\n";      // Write line 2
    filestream.close();                 // Close file
  } else {
    cout << "File opening is fail.";    // Error message
  }
  return 0;
}
