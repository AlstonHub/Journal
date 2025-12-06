#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <limits>
using namespace std;

struct Entry {
    string date;
    string content;
};

vector<Entry> journal;
string userName;

void saveJournal() {
    ofstream file("journal.txt");
    if (!file) return;
    for (int i = 0; i < journal.size(); i++) {
        file << journal[i].date << "|" << journal[i].content << "\n";
    }
    file.close();
}

void loadJournal() {
    ifstream file("journal.txt");
    if (!file) return;
    string line;
    while (getline(file, line)) {
        if (line.size() < 3) continue;
        string date = line.substr(0, line.find('|'));
        string content = line.substr(line.find('|') + 1);
        journal.push_back({ date, content });
    }
    file.close();
}

void pauseAndClear() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void addEntry() {
    string date;
    string content;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "\n" << string(36, '-') << "\n";
    cout << "           Add a new entry            \n";
    cout << string(36, '-') << "\n";
    cout << "Enter date (MM/DD/YYYY): ";
    getline(cin, date);

    string title = "Start Writting :)";
    int width = 36;
    int padding = (width - title.size()) / 2;
    cout << string(padding, ' ') << title << "\n";
    cout << string(width, '-') << "\n\n";

    string line;
    int totalWords = 0;
    content = "";
    while (true) {
        getline(cin, line);
        if (line.empty()) break;
        content += line + "\n";

        int wordCount = 0;
        bool inWord = false;
        for (char c : line) {
            if (isspace(c)) {
                if (inWord) {
                    wordCount++;
                    inWord = false;
                }
            }
            else {
                inWord = true;
            }
        }
        if (inWord) wordCount++;

        totalWords += wordCount;
    }

    journal.push_back({ date, content });
    saveJournal();
    cout << "\nEntry has been added \n";
    cout << "Total words: " << totalWords << "\n";
    pauseAndClear();
}

void viewEntries() {
    cout << "\n========== " << userName << "'s Journal Entires  ==========\n";
    if (journal.size() == 0) {
        cout << "No entries yet.\n";
    }
    else {
        for (int i = 0; i < journal.size(); i++) {
            cout << i + 1 << ". " << journal[i].date << " - " << journal[i].content << "\n";
        }
    }
    cout << string(41, '=') << "\n";
    pauseAndClear();
}

void searchByDate() {
    string date;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "\n" << string(36, '-') << "\n";
    cout << "          Search By Date            \n";
    cout << string(36, '-') << "\n";
    cout << "Enter date to search (MM/DD/YYYY): ";
    getline(cin, date);
    bool found = false;
    cout << "\n=== Search Results for " << date << " ===\n";
    for (int i = 0; i < journal.size(); i++) {
        if (journal[i].date == date) {
            cout << i + 1 << ". " << journal[i].content << "\n";
            found = true;
        }
    }
    if (!found) {
        cout << "No entries found for that date.\n";
    }
    cout << string(36, '-') << "\n";
    pauseAndClear();
}

void searchByKeyword() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string keyword;
    cout << "\n" << string(36, '-') << "\n";
    cout << "         Search By Keyword        \n";
    cout << string(36, '-') << "\n";
    cout << "Enter keyword to search: ";
    getline(cin, keyword);
    bool found = false;
    cout << "\n=== Search Results for \"" << keyword << "\" ===\n";
    for (int i = 0; i < journal.size(); i++) {
        if (journal[i].content.find(keyword) != string::npos) {
            cout << i + 1 << ". " << journal[i].date << " - " << journal[i].content << "\n";
            found = true;
        }
    }
    if (!found) {
        cout << "No entries contain that keyword.\n";
    }
    cout << string(36, '-') << "\n";
    pauseAndClear();
}

void deleteEntry() {
    if (journal.size() == 0) {
        cout << "\nNo entries to delete.\n";
        pauseAndClear();
        return;
    }
    viewEntries();
    int del;
    cout << "\nEnter the number of the entry to delete: ";
    cin >> del;
    if (del < 1 || del > journal.size()) {
        cout << "Invalid entry number.\n";
        pauseAndClear();
        return;
    }
    string confirm;
    cout << "Are you sure you want to delete this entry? (Yes/No): ";
    cin >> confirm;
    for (char& c : confirm) c = tolower(c);
    if (confirm == "y" || confirm == "yes") {
        journal.erase(journal.begin() + del - 1);
        saveJournal();
        cout << "Entry is deleted.\n";
    }
    else {
        cout << "Deletion canceled.\n";
    }
    pauseAndClear();
}

void showMenu() {
    cout << "\n" << string(36, '-') << "\n";
    cout << "           " << userName << "'s Journal         \n";
    cout << string(36, '-') << "\n";
    cout << "You have " << journal.size() << " past entries.\n";
    cout << string(36, '-') << "\n";
    cout << "1. Add Entry\n";
    cout << "2. View All Entries\n";
    cout << "3. Search Entries by Date\n";
    cout << "4. Delete an Entry\n";
    cout << "5. Search Entries by Keyword\n";
    cout << "6. Quit\n";
    cout << string(36, '-') << "\n";
    cout << "Choose an option: ";
}

int main() {
    ifstream nameFile("username.txt");
    if (nameFile.is_open()) {
        getline(nameFile, userName);
        nameFile.close();
    }
    else {
        cout << "Enter your name: ";
        getline(cin, userName);
        ofstream outFile("username.txt");
        outFile << userName;
        outFile.close();
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    }

    loadJournal();
    int choice;
    while (true) {
        showMenu();
        cin >> choice;
        switch (choice) {
        case 1:
            addEntry();
            break;
        case 2:
            viewEntries();
            break;
        case 3:
            searchByDate();
            break;
        case 4:
            deleteEntry();
            break;
        case 5:
            searchByKeyword();
            break;
        case 6:
            cout << "\nGoodbye, " << userName << "!\n";
            return 0;
        default:
            cout << "\nInvalid choice. Press Enter to try again";
            pauseAndClear();
        }
        cout << "\n";
    }
}