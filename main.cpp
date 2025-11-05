#include <iostream>
#include <fstream>
#include <string>
#include "calculator.h"


int main() {
    std::string fileName;                   // Variable to store filename
    std::cout << "Enter the filename: ";    // Asks for filename from user
    std::cin >> fileName;                   // Reads filename

    std::ifstream infile(fileName);             // Opens file

    std::string num1, num2;                 // Variable to store the two numbers   
    while (infile >> num1 >> num2) {        // Read strings from file
        std::cout << "----------------------------------------\n";
        std::cout << "Input: " << num1 << " " << num2 << std::endl;     // Print numbers

        // Checks if first number valid
        if (!isValidDouble(num1)) {
            std::cout << "Invalid number: " << num1 << std::endl;
            continue;
        }
        // Checks if second number valid
        if (!isValidDouble(num2)) {
            std::cout << "Invalid number: " << num2 << std::endl;
            continue;
        }
        // Adds numbers
        std::string result = addStrings(num1, num2);
        // Prints result
        std::cout << num1 << " + " << num2 << " = " << result << std::endl;
    }

    return 0;
}
