#include <iostream>
#include "Adder.h"
using namespace std;

int main() {
    Adder calc;             // Create an object of Adder
    int num1, num2;

    cout << "Enter first number: ";
    cin >> num1;

    cout << "Enter second number: ";
    cin >> num2;

    int result = calc.add(num1, num2);  // Call the add() function

    cout << "The sum is: " << result << endl;
    return 0;
}