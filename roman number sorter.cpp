#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Base class for handling Roman numerals
class Roman {
protected:
    string romanNumeral;

public:
    Roman(string numeral = "") : romanNumeral(numeral) {}

    // Method to convert Roman numeral to decimal
    int convertToDecimal(string r) {
        int value = 0;
        for (int i = 0; i < r.length(); i++) {
            switch (r[i]) {
                case 'I':
                    if (i + 1 < r.length() && (r[i + 1] == 'V' || r[i + 1] == 'X')) {
                        value -= 1;
                    } else {
                        value += 1;
                    }
                    break;
                case 'V':
                    value += 5;
                    break;
                case 'X':
                    if (i + 1 < r.length() && (r[i + 1] == 'L' || r[i + 1] == 'C')) {
                        value -= 10;
                    } else {
                        value += 10;
                    }
                    break;
                case 'L':
                    value += 50;
                    break;
                case 'C':
                    value += 100;
                    break;
                default:
                    throw invalid_argument("Invalid Roman numeral character.");
            }
        }
        return value;
    }
};

// Derived class for sorting Roman numerals
class RomanSorter : public Roman {
private:
    string romanNumerals[50];
    int size;

public:
    RomanSorter() : Roman(), size(0) {}

    // Method to load Roman numerals from file
    void loadFromFile(const string& filename) {
        ifstream file(filename);
        if (!file) {
            throw runtime_error("Could not open file " + filename);
        }

        size = 0;
        while (file >> romanNumerals[size]) {
            size++;
        }
        file.close();
    }

    // Bubble sort for Roman numerals
    void sortNumerals() {
        for (int i = 0; i < size - 1; i++) {
            for (int j = 0; j < size - i - 1; j++) {
                if (convertToDecimal(romanNumerals[j]) > convertToDecimal(romanNumerals[j + 1])) {
                    // Swap the numerals
                    string temp = romanNumerals[j];
                    romanNumerals[j] = romanNumerals[j + 1];
                    romanNumerals[j + 1] = temp;
                }
            }
        }
    }

    // Method to display sorted Roman numerals
    void displayNumerals() const {
        for (int i = 0; i < size; i++) {
            cout << romanNumerals[i] << " ";
        }
        cout << endl;
    }

    // Method to save sorted numerals to file
    void saveToFile(const string& filename) const {
        ofstream file(filename);
        if (!file) {
            throw runtime_error("Could not open file " + filename);
        }

        for (int i = 0; i < size; i++) {
            file << romanNumerals[i] << " ";
        }
        file.close();
    }
};

int main() {
    try {
        RomanSorter sorter;

        // Load unsorted Roman numerals from file
        sorter.loadFromFile("roman_numerals.txt");

        cout << "Unsorted Roman numerals:" << endl;
        sorter.displayNumerals();

        // Sort the Roman numerals
        sorter.sortNumerals();

        cout << "Sorted Roman numerals:" << endl;
        sorter.displayNumerals();

        // Save sorted numerals to a new file
        sorter.saveToFile("sorted_roman_numerals.txt");

        cout << "Sorted Roman numerals saved to 'sorted_roman_numerals.txt'." << endl;
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
    }

    return 0;
}
