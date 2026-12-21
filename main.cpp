#include <cctype>
#include <fstream>
#include <iostream>
#include <map>
#include <string>

using namespace std;

// Stores the purchase total alongside the item spelling shown in the input file.
struct ItemRecord {
    string displayName;
    int frequency = 0;
};

class GroceryTracker {
public:
    // Reads all purchased items once when the program starts.
    bool LoadPurchases(const string& fileName) {
        ifstream inputFile(fileName);
        if (!inputFile.is_open()) {
            cerr << "Error: Could not open " << fileName << ".\n";
            return false;
        }

        string item;
        while (getline(inputFile, item)) {
            item = Trim(item);
            if (item.empty()) {
                continue; // Skip blank lines rather than counting them as items.
            }

            const string key = ToLower(item);
            ItemRecord& record = itemFrequencies[key];
            if (record.frequency == 0) {
                record.displayName = item;
            }
            ++record.frequency;
        }
        if (inputFile.bad()) {
            cerr << "Error: Could not finish reading the input file.\n";
            return false;
        }
        return true;
    }

    // Creates the required backup automatically, before showing the menu.
    bool SaveBackup(const string& fileName) const {
        ofstream outputFile(fileName);
        if (!outputFile.is_open()) {
            cerr << "Error: Could not create " << fileName << ".\n";
            return false;
        }
        for (const auto& entry : itemFrequencies) {
            outputFile << entry.second.displayName << ' ' << entry.second.frequency << '\n';
        }
        outputFile.close();
        if (!outputFile) {
            cerr << "Error: Could not finish writing the backup file.\n";
            return false;
        }
        return true;
    }

    // Case-insensitive lookup returns zero for items not in the purchase log.
    int GetFrequency(const string& itemName) const {
        const string key = ToLower(Trim(itemName));
        const auto found = itemFrequencies.find(key);
        return found == itemFrequencies.end() ? 0 : found->second.frequency;
    }

    void PrintFrequencies() const {
        cout << "\nItem purchase frequencies:\n";
        for (const auto& entry : itemFrequencies) {
            cout << entry.second.displayName << ' ' << entry.second.frequency << '\n';
        }
    }

    void PrintHistogram() const {
        cout << "\nPurchase histogram (* = 1 purchase):\n";
        for (const auto& entry : itemFrequencies) {
            cout << entry.second.displayName << ' '
                 << string(entry.second.frequency, '*') << '\n';
        }
    }

private:
    map<string, ItemRecord> itemFrequencies; // Sorted keys keep reports consistent.

    static string Trim(const string& value) {
        const size_t start = value.find_first_not_of(" \t\r\n");
        if (start == string::npos) {
            return "";
        }
        const size_t end = value.find_last_not_of(" \t\r\n");
        return value.substr(start, end - start + 1);
    }

    static string ToLower(string value) {
        for (char& character : value) {
            character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
        }
        return value;
    }
};

int main() {
    const string inputFileName = "CS210_Project_Three_Input_File.txt";
    GroceryTracker tracker;

    if (!tracker.LoadPurchases(inputFileName) || !tracker.SaveBackup("frequency.dat")) {
        cout << "Check that the input file is beside the project file and try again.\n";
        return 1;
    }

    while (true) {
        cout << "\n=== Corner Grocer Item Tracker ===\n"
             << "1. Find the frequency of an item\n"
             << "2. Display all item frequencies\n"
             << "3. Display histogram\n"
             << "4. Exit\n"
             << "Enter your choice (1-4): ";

        string choice;
        if (!getline(cin, choice)) {
            cout << "\nInput closed. Exiting.\n";
            break;
        }

        if (choice == "1") {
            cout << "Enter item name: ";
            string itemName;
            if (!getline(cin, itemName)) {
                cout << "\nInput closed. Exiting.\n";
                break;
            }
            if (itemName.find_first_not_of(" \t\r\n") == string::npos) {
                cout << "Please enter an item name.\n";
            } else {
                cout << "Frequency: " << tracker.GetFrequency(itemName) << '\n';
            }
        } else if (choice == "2") {
            tracker.PrintFrequencies();
        } else if (choice == "3") {
            tracker.PrintHistogram();
        } else if (choice == "4") {
            cout << "Thank you for using Corner Grocer. Goodbye!\n";
            break;
        } else {
            cout << "Invalid selection. Please enter 1, 2, 3, or 4.\n";
        }
    }
    return 0;
}
