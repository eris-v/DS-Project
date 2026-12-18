#include "Validation.h"
#include <iostream>
#include <string>

using namespace std;

string trimString(const string& str) {
    string s = str;
    while (!s.empty() && (s.front() == ' ' || s.front() == '\t' || s.front() == '\n')) {
        s.erase(0, 1);
    }
    while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\n')) {
        s.pop_back();
    }
    return s;
}

int getValidInt(const string& prompt, int minVal, int maxVal) {
    while (true) {
        cout << prompt;
        string input;
        getline(cin, input);
        input = trimString(input);

        try {
            size_t pos;
            int value = stoi(input, &pos);
            if (pos == input.length() && value >= minVal && value <= maxVal) {
                return value;
            }
        }
        catch (...) {}

        cout << "Invalid input. Enter a whole number between " << minVal << " and " << maxVal << ".\n";
    }
}

double getValidDouble(const string& prompt, double minVal, double maxVal) {
    while (true) {
        cout << prompt;
        string input;
        getline(cin, input);
        input = trimString(input);

        try {
            size_t pos;
            double value = stod(input, &pos);
            if (pos == input.length() && value >= minVal && value <= maxVal) {
                return value;
            }
        }
        catch (...) {}

        cout << "Invalid input. Enter a number between " << minVal << " and " << maxVal << ".\n";
    }
}

string getNonEmptyString(const string& prompt) {
    while (true) {
        cout << prompt;
        string input;
        getline(cin, input);
        input = trimString(input);

        if (!input.empty() && (int)input.find('|') == -1) {
            return input;
        }
        cout << "Invalid input. Cannot be empty or contain '|'.\n";
    }
}

void pauseScreen() {
    cout << "\nPress Enter to continue";
    cin.get();
}
