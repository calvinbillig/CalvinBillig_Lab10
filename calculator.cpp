#include "calculator.h"
#include <string>
#include <algorithm>
#include <cctype>
#include <cmath>


// Function: isValidDobule -- Checks if a string is a valid format
bool isValidDouble(const std::string &s) {
    if (s.empty()) return false;                // Checks if empty
    bool hasDot = false, hasDigit = false;
    size_t i = 0;
    if (s[i] == '+' || s[i] == '-') i++;        // Checks sign

    // Loops through remaining characters
    for (; i < s.size(); ++i) {
        if (std::isdigit(s[i])) hasDigit = true;   
        else if (s[i] == '.') {                     // Checks for one '.' for decimal
            if (hasDot) return false;
            hasDot = true;
        } else return false;                    // Else is invalid
    }
    return hasDigit;        
}

// Function: stripLeadingZeros -- Removes unnecessary leading zeros
static std::string stripLeadingZeros(std::string s) {
    bool negative = false;      // If number is negative
    if (s[0] == '-') {          // Checks for '-' sign
        negative = true;
        s = s.substr(1);        // Removes sign to remove the zeros
    }

    // Find first nonzero 
    size_t pos = s.find_first_not_of('0');

    // If all nonzero then = '0'
    if (pos == std::string::npos) s = "0";
    else s = s.substr(pos);                 // Remove leading zeros

    if (negative && s != "0") s = "-" + s;  // If negative add the '-' back
    return s;
}

// Function: addPositiveStrings -- Add two non-negative integers as strings
static std::string addPositiveStrings(std::string a, std::string b) {
    std::string result;     // Store in reverse
    int carry = 0;

    // Make strings same length by add zeros in front
    while (a.size() < b.size()) a = "0" + a;
    while (b.size() < a.size()) b = "0" + b;

    // Add from right to left
    for (int i = a.size() - 1; i >= 0; --i) {
        int sum = (a[i] - '0') + (b[i] - '0') + carry;
        carry = sum / 10;
        sum %= 10;
        result += (sum + '0');
    }

    // If there is a carry, add to end
    if (carry) result += (carry + '0');
    // Reverse result 
    std::reverse(result.begin(), result.end());
    // Use function: stripLeadingZeros to return the result
    return stripLeadingZeros(result);
}

// Function: subtractPositiveStrings -- Subtracts a smaller non-negative integer string from larger one
static std::string subtractPositiveStrings(std::string a, std::string b) {
    std::string result;         // Reverse result
    bool negative = false;      // Marks result if result is negative

    // If b > a, swap and mark result as negative
    if (a.size() < b.size() || (a.size() == b.size() && a < b)) {
        std::swap(a, b);
        negative = true;
    }

    // Add zeros to shorter string to get same length
    while (b.size() < a.size()) b = "0" + b;

    int borrow = 0;

    // Subtract from right to left
    for (int i = a.size() - 1; i >= 0; --i) {
        int diff = (a[i] - '0') - (b[i] - '0') - borrow;
        // If negative, borrow 10 from next digit
        if (diff < 0) {
            diff += 10;
            borrow = 1;
        } else borrow = 0;
        result += (diff + '0');
    }
    // Reverse result
    std::reverse(result.begin(), result.end());
    // Use function: stripLeadingZeros to return the result
    result = stripLeadingZeros(result);
    // Add '-' sign if negative
    if (negative && result != "0") result = "-" + result;
    return result;
}

// Function: addStrings -- Adds two signed decimal numbers represented as strings
std::string addStrings(const std::string &a, const std::string &b) {
    // Detects signs
    bool negA = (a[0] == '-');
    bool negB = (b[0] == '-');

    // Removes '+' or '-' when processing
    std::string A = a;
    std::string B = b;
    if (A[0] == '+' || A[0] == '-') A = A.substr(1);
    if (B[0] == '+' || B[0] == '-') B = B.substr(1);

    // Splits into integer and fractional parts
    auto splitParts = [](const std::string &s) {
        size_t dot = s.find('.');
        if (dot == std::string::npos) return std::pair{s, std::string("0")};
        return std::pair{s.substr(0, dot), s.substr(dot + 1)};
    };

    // Seperates integer and fractional parts
    auto [intA, fracA] = splitParts(A);
    auto [intB, fracB] = splitParts(B);

    // Adds zeros to get same lenght for fractional parts
    while (fracA.size() < fracB.size()) fracA += "0";
    while (fracB.size() < fracA.size()) fracB += "0";

    // If both decimals, combine fractional + integer logic
    std::string fracResult = "0";
    if (fracA != "0" || fracB != "0") {
        // Add or subtract fractional parts first
        if (negA == negB) {
            fracResult = addPositiveStrings(fracA, fracB);  // Add fractional
            if (fracResult.size() > fracA.size()) {
                // carry into integer part
                fracResult = fracResult.substr(1);
                intA = addPositiveStrings(intA, "1");       
            }
        } else {    // If numbers have different signs, subtract fractional
            fracResult = subtractPositiveStrings(fracA, fracB);
            // If subtraction is negative
            if (fracResult[0] == '-') {
                fracResult = fracResult.substr(1);
                intA = subtractPositiveStrings(intA, "1");
            }
        }
    }

    // Integer part
    std::string result;
    if (negA == negB) {
        // Both have same sign, add integer parts
        result = addPositiveStrings(intA, intB);
        if (negA) result = "-" + result;    // If negative add '-'
    } else {
        result = subtractPositiveStrings(intA, intB);   // If different signs, subtract
    }

    if (fracA != "0" || fracB != "0") {
        // Remove extra zeros in decimal part
        while (!fracResult.empty() && fracResult.back() == '0')
            fracResult.pop_back();
        if (!fracResult.empty()) result += "." + fracResult;
    }

    // Use function: stripLeadingZeros to return the result
    return stripLeadingZeros(result);
}
