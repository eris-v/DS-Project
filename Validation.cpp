#include "Validation.h"
#include <iostream>
#include <limits>
#include <cctype>

using namespace std;

string trimString(const string& str) {
    int start = 0;
    while (start < (int)str.length() && isspace((unsigned char)str[start])) {
        start++;
    }
    if (start == (int)str.length()) return "";

    int end = (int)str.length() - 1;
    while (end > start && isspace((unsigned char)str[end])) {
        end--;
    }
    return str.substr(start, end - start + 1);
}

int getValidInt(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (!(cin >> value)) {
            cout << "Invalid input. Please enter a whole number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }


        char extra;
        bool hasExtra = false;
        while (cin.get(extra) && extra != '\n') {
            if (!isspace((unsigned char)extra)) {
                hasExtra = true;
            }
        }

        if (hasExtra) {
            cout << "Invalid input. Numbers only, please.\n";
            continue;
        }

        if (value < minVal || value > maxVal) {
            cout << "Out of range. Enter a number between " << minVal << " and " << maxVal << ".\n";
            continue;
        }

        return value;
    }
}

double getValidDouble(const string& prompt, double minVal, double maxVal) {
    double value;
    while (true) {
        cout << prompt;
        if (!(cin >> value)) {
            cout << "Invalid input. Please enter a valid number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        char extra;
        bool hasExtra = false;
        while (cin.get(extra) && extra != '\n') {
            if (!isspace((unsigned char)extra)) {
                hasExtra = true;
            }
        }

        if (hasExtra) {
            cout << "Invalid input. Numbers only, please.\n";
            continue;
        }

        if (value < minVal || value > maxVal) {
            cout << "Out of range. Enter a value between " << minVal << " and " << maxVal << ".\n";
            continue;
        }

        return value;
    }
}

string getNonEmptyString(const string& prompt) {
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);
        input = trimString(input);

        if (input.empty()) {
            cout << "Input cannot be empty. Please try again.\n";
            continue;
        }
        if (input.find('|') != string::npos) {
            cout << "Input cannot contain the '|' character. Please try again.\n";
            continue;
        }
        return input;
    }
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.get();
}
