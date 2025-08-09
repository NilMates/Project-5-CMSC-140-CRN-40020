/*
 * Class: CMSC140 CRN 40020
 * Instructor:Ping-Weng Tsai
 * Project5
 * Description: Lo Shu Magic Square Array
 * Due Date: 05/09/2025
 * I pledge that I have completed the programming assignment independently.
   I have not copied the code from a student or any source.
   I have not given my code to any student.
   Print your Name here: Nathan Tesfaye
*/
#include <iostream>
using namespace std;

// Global constants 
const int ROWS = 3;  // The number of rows in the array
const int COLS = 3;  // The number of columns in the array
const int MIN = 1;   // The value of the smallest number
const int MAX = 9;   // The value of the largest number

// Function prototypes
bool isMagicSquare(int arrayRow1[], int arrayRow2[], int arrayRow3[], int size);
bool checkRange(int arrayRow1[], int arrayRow2[], int arrayRow3[], int size, int min, int max);
bool checkUnique(int arrayRow1[], int arrayRow2[], int arrayRow3[], int size);
bool checkRowSum(int arrayrow1[], int arrayrow2[], int arrayrow3[], int size);
bool checkColSum(int arrayrow1[], int arrayrow2[], int arrayrow3[], int size);
bool checkDiagSum(int arrayrow1[], int arrayrow2[], int arrayrow3[], int size);
void fillArray(int arrayRow1[], int arrayRow2[], int arrayRow3[], int size);
void showArray(int arrayrow1[], int arrayrow2[], int arrayrow3[], int size);

int main()
{
    // Define a Lo Shu Magic Square using 3 parallel arrays corresponding to each row of the grid
    int magicArrayRow1[COLS], magicArrayRow2[COLS], magicArrayRow3[COLS];

    // Fill from user
    fillArray(magicArrayRow1, magicArrayRow2, magicArrayRow3, COLS);

    // Display the square
    cout << "\nYou entered:\n";
    showArray(magicArrayRow1, magicArrayRow2, magicArrayRow3, COLS);

    // Check magic square
    if (isMagicSquare(magicArrayRow1, magicArrayRow2, magicArrayRow3, COLS)) {
        cout << "\nThis is a Lo Shu magic square!\n";
    }
    else {
        cout << "\nThis is NOT a Lo Shu magic square.\n";
    }

    // Conclusion
    cout << "------------------------------------------------" << endl;
    cout << "Thank you for running my project!" << endl;
    cout << "PROGRAMMER: Nathan Tesfaye" << endl;
    cout << "CMSC140 Project 5" << endl;
    cout << "Due Date: 08/09/2025" << endl;

    return 0;
}

// Fill the arrays with validated user input
void fillArray(int arrayRow1[], int arrayRow2[], int arrayRow3[], int size) {
    int value;
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < size; ++c) {
            while (true) {
                cout << "Enter value for row " << (r + 1) << ", col " << (c + 1)
                    << " (" << MIN << "-" << MAX << "): ";
                if (!(cin >> value)) {
                    // invalid non-integer input
                    cout << "Invalid input — please enter an integer.\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    continue;
                }
                if (value < MIN || value > MAX) {
                    cout << "Value out of range. Please enter a number between "
                        << MIN << " and " << MAX << ".\n";
                    continue;
                }
                // assign to correct row array
                if (r == 0) arrayRow1[c] = value;
                else if (r == 1) arrayRow2[c] = value;
                else arrayRow3[c] = value;
                break;
            }
        }
    }
}

// Display the 3x3 arrays
void showArray(int arrayRow1[], int arrayRow2[], int arrayRow3[], int size) {
    for (int c = 0; c < size; ++c) cout << arrayRow1[c] << (c < size - 1 ? " " : "");
    cout << "\n";
    for (int c = 0; c < size; ++c) cout << arrayRow2[c] << (c < size - 1 ? " " : "");
    cout << "\n";
    for (int c = 0; c < size; ++c) cout << arrayRow3[c] << (c < size - 1 ? " " : "");
    cout << "\n";
}

// Check all magic-square conditions
bool isMagicSquare(int arrayRow1[], int arrayRow2[], int arrayRow3[], int size) {
    // Must be in range, unique, rows equal, cols equal, diagonals equal
    if (!checkRange(arrayRow1, arrayRow2, arrayRow3, size, MIN, MAX)) return false;
    if (!checkUnique(arrayRow1, arrayRow2, arrayRow3, size)) return false;
    if (!checkRowSum(arrayRow1, arrayRow2, arrayRow3, size)) return false;
    if (!checkColSum(arrayRow1, arrayRow2, arrayRow3, size)) return false;
    if (!checkDiagSum(arrayRow1, arrayRow2, arrayRow3, size)) return false;
    return true;
}

// Ensure all numbers are within [min, max]
bool checkRange(int arrayRow1[], int arrayRow2[], int arrayRow3[], int size, int min, int max) {
    for (int i = 0; i < size; ++i) {
        if (arrayRow1[i] < min || arrayRow1[i] > max) return false;
        if (arrayRow2[i] < min || arrayRow2[i] > max) return false;
        if (arrayRow3[i] < min || arrayRow3[i] > max) return false;
    }
    return true;
}

// Ensure each number 1..9 appears at most once across the entire 3x3 square
bool checkUnique(int arrayRow1[], int arrayRow2[], int arrayRow3[], int size) {
    int counts[MAX + 1] = { 0 }; // index 0 unused
    for (int i = 0; i < size; ++i) {
        ++counts[arrayRow1[i]];
        ++counts[arrayRow2[i]];
        ++counts[arrayRow3[i]];
    }
    for (int v = MIN; v <= MAX; ++v) {
        if (counts[v] > 1) return false; // duplicate found
        if (counts[v] == 0) {
            // For Lo Shu each of 1..9 should appear exactly once.
            // If requirement is only "no duplicates" then remove this check.
            return false;
        }
    }
    return true;
}

// Check that all row sums are equal
bool checkRowSum(int arrayrow1[], int arrayrow2[], int arrayrow3[], int size) {
    int sum1 = 0, sum2 = 0, sum3 = 0;
    for (int i = 0; i < size; ++i) {
        sum1 += arrayrow1[i];
        sum2 += arrayrow2[i];
        sum3 += arrayrow3[i];
    }
    return (sum1 == sum2) && (sum2 == sum3);
}

// Check that all column sums are equal
bool checkColSum(int arrayrow1[], int arrayrow2[], int arrayrow3[], int size) {
    int col0 = arrayrow1[0] + arrayrow2[0] + arrayrow3[0];
    int col1 = arrayrow1[1] + arrayrow2[1] + arrayrow3[1];
    int col2 = arrayrow1[2] + arrayrow2[2] + arrayrow3[2];
    return (col0 == col1) && (col1 == col2);
}

// Check that the two diagonals have the same sum (and equal to rows/cols if other checks passed)
bool checkDiagSum(int arrayrow1[], int arrayrow2[], int arrayrow3[], int size) {
    int diag1 = arrayrow1[0] + arrayrow2[1] + arrayrow3[2];
    int diag2 = arrayrow1[2] + arrayrow2[1] + arrayrow3[0];
    return diag1 == diag2;
}
