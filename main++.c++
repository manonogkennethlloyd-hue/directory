#include <iostream>
#include <direct.h>     // _mkdir, _chdir, _getcwd
#include <windows.h>    // FindFirstFile, FindNextFile
#include <string>       // std::string
#include <limits>       // numeric_limits for input validation

using namespace std;

// Function to get current working directory as a string
string getCurrentDirectory() {
    char buffer[MAX_PATH];
    _getcwd(buffer, MAX_PATH);
    return string(buffer);
}

// Simple wildcard pattern matching function (* and ?)
bool wildcardMatch(const string& pattern, const string& str) {
    size_t p = 0, s = 0;
    size_t star = string::npos, match = 0;
    while (s < str.size()) {
        if (p < pattern.size() &&
            (pattern[p] == '?' || tolower(pattern[p]) == tolower(str[s]))) {
            ++p; ++s;
        }
        else if (p < pattern.size() && pattern[p] == '*') {
            star = p++;
            match = s;
        }
        else if (star != string::npos) {
            p = star + 1;
            s = ++match;
        }
        else {
            return false;
        }
    }
    while (p < pattern.size() && pattern[p] == '*') ++p;
    return p == pattern.size();
}

// List all files in directory
void listAllFiles(const string& dir) {
    cout << "\n--- All Files in " << dir << " ---\n";

    WIN32_FIND_DATA findData;
    HANDLE hFind = FindFirstFile((dir + "\\*").c_str(), &findData);

    if (hFind == INVALID_HANDLE_VALUE) {
        cout << "Cannot access directory or no files found.\n";
        return;
    }

    do {
        if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            cout << " - " << findData.cFileName << "\n";
        }
    } while (FindNextFile(hFind, &findData));

    FindClose(hFind);
}

// List files filtered by extension (e.g., ".txt")
void listFilesByExtension(const string& dir) {
    cout << "Enter extension (include dot, e.g., .txt): ";
    string ext;
    cin >> ext;

    if (ext.empty() || ext[0] != '.') {
        cout << "Invalid extension format.\n";
        return;
    }

    cout << "\n--- Files with extension '" << ext << "' ---\n";

    WIN32_FIND_DATA findData;
    HANDLE hFind = FindFirstFile((dir + "\\*" + ext).c_str(), &findData);

    if (hFind == INVALID_HANDLE_VALUE) {
        cout << "No files with extension " << ext << " found.\n";
        return;
    }

    bool found = false;
    do {
        if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            cout << " - " << findData.cFileName << "\n";
            found = true;
        }
    } while (FindNextFile(hFind, &findData));
    FindClose(hFind);

    if (!found) {
        cout << "No files with extension " << ext << " found.\n";
    }
}

// List files that match a wildcard pattern (like moha*.*)
void listFilesByPattern(const string& dir) {
    cout << "Enter filename pattern (use * and ? as wildcards, e.g., moha*.*): ";
    string pattern;
    cin >> pattern;

    cout << "\n--- Files matching pattern '" << pattern << "' ---\n";

    WIN32_FIND_DATA findData;
    HANDLE hFind = FindFirstFile((dir + "\\*").c_str(), &findData);
    if (hFind == INVALID_HANDLE_VALUE) {
        cout << "No files found.\n";
        return;
    }

    bool found = false;
    do {
        if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            string filename = findData.cFileName;
            if (wildcardMatch(pattern, filename)) {
                cout << " - " << filename << "\n";
                found = true;
            }
        }
    } while (FindNextFile(hFind, &findData));
    FindClose(hFind);

    if (!found) {
        cout << "No files matching pattern found.\n";
    }
}

// Submenu for listing files
void listFiles() {
    string currentDir = getCurrentDirectory();
    int choice;
    do {
        cout << "\n[List Files Menu]\n";
        cout << "[1] List All Files\n";
        cout << "[2] List Files by Extension\n";
        cout << "[3] List Files by Pattern\n";
        cout << "[4] Go Back\n";
        cout << "Select option: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number between 1 and 4.\n";
            continue;
        }

        switch (choice) {
            case 1: listAllFiles(currentDir); break;
            case 2: listFilesByExtension(currentDir); break;
            case 3: listFilesByPattern(currentDir); break;
            case 4: return;  // Back to main menu
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (true);
}

// Create directory if it doesn't exist
void createDirectory() {
    cout << "Enter new directory name: ";
    string dirName;
    cin >> dirName;

    if (dirName.empty()) {
        cout << "Directory name cannot be empty.\n";
        return;
    }

    if (_access(dirName.c_str(), 0) == 0) {
        cout << "Error: Directory \"" << dirName << "\" already exists.\n";
        return;
    }

    if (_mkdir(dirName.c_str()) == 0) {
        cout << "Directory \"" << dirName << "\" created successfully.\n";
    } else {
        cout << "Failed to create directory \"" << dirName << "\".\n";
    }
}

// Change current working directory
void changeDirectory() {
    cout << "Enter path to change directory: ";
    string path;
    cin >> path;

    if (_chdir(path.c_str()) == 0) {
        cout << "Current directory changed to: " << getCurrentDirectory() << "\n";
    } else {
        cout << "Error: Invalid directory path or access denied.\n";
    }
}

// Main menu loop
int main() {
    int choice;
    do {
        cout << "\n=== Directory Management System ===\n";
        cout << "Current Directory: " << getCurrentDirectory() << "\n";
        cout << "[1] List Files\n";
        cout << "[2] Create Directory\n";
        cout << "[3] Change Directory\n";
        cout << "[4] Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number between 1 and 4.\n";
            continue;
        }

        switch (choice) {
            case 1: listFiles(); break;
            case 2: createDirectory(); break;
            case 3: changeDirectory(); break;
            case 4: cout << "Exiting program.\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 4);

    return 0;
}
