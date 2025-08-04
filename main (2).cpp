#include <iostream>
#include <string>
#include <filesystem>
#include <regex>

namespace fs = std::filesystem;
using namespace std;

void listAllFiles(const fs::path& path) {
    cout << "Files in directory: " << path << "\n";
    for (const auto& entry : fs::directory_iterator(path)) {
        if (fs::is_regular_file(entry.status()))
            cout << entry.path().filename().string() << endl;
    }
}

void listFilesByExtension(const fs::path& path, const string& ext) {
    cout << "Files with extension " << ext << " in " << path << ":\n";
    for (const auto& entry : fs::directory_iterator(path)) {
        if (fs::is_regular_file(entry) && entry.path().extension() == ext)
            cout << entry.path().filename().string() << endl;
    }
}

void listFilesByPattern(const fs::path& path, const string& pattern) {
    regex re(regex_replace(pattern, regex(R"(\*)"), ".*"));
    cout << "Files matching pattern '" << pattern << "':\n";
    for (const auto& entry : fs::directory_iterator(path)) {
        if (fs::is_regular_file(entry)) {
            string filename = entry.path().filename().string();
            if (regex_match(filename, re))
                cout << filename << endl;
        }
    }
}

void listFiles() {
    fs::path current = fs::current_path();
    int choice;
    string ext, pattern;

    cout << "\n[1] List All Files\n[2] List Files by Extension\n[3] List Files by Pattern\nEnter choice: ";
    cin >> choice;

    switch (choice) {
        case 1:
            listAllFiles(current);
            break;
        case 2:
            cout << "Enter extension (e.g., .txt): ";
            cin >> ext;
            listFilesByExtension(current, ext);
            break;
        case 3:
            cout << "Enter pattern (e.g., moha*.*): ";
            cin >> pattern;
            listFilesByPattern(current, pattern);
            break;
        default:
            cout << "Invalid choice!\n";
    }
}

void createDirectory() {
    string dirname;
    cout << "Enter new directory name: ";
    cin >> dirname;
    if (!fs::exists(dirname)) {
        if (fs::create_directory(dirname)) {
            cout << "Directory '" << dirname << "' created successfully.\n";
        } else {
            cout << "Failed to create directory.\n";
        }
    } else {
        cout << "Error: Directory already exists.\n";
    }
}

void changeDirectory() {
    int choice;
    cout << "\n[1] Move to Parent\n[2] Move to Root\n[3] Enter Custom Path\nEnter choice: ";
    cin >> choice;

    fs::path current = fs::current_path();
    fs::path newPath;

    switch (choice) {
        case 1:
            newPath = current.parent_path();
            break;
        case 2:
            newPath = current.root_path();
            break;
        case 3: {
            cout << "Enter path: ";
            string inputPath;
            cin.ignore();
            getline(cin, inputPath);
            newPath = inputPath;
            break;
        }
        default:
            cout << "Invalid choice.\n";
            return;
    }

    if (fs::exists(newPath) && fs::is_directory(newPath)) {
        fs::current_path(newPath);
        cout << "Current directory changed to: " << fs::current_path() << endl;
    } else {
        cout << "Error: Directory does not exist or path is invalid.\n";
    }
}

void mainMenu() {
    int choice;
    do {
        cout << "\n--- Directory Management System ---\n";
        cout << "[1] List Files\n[2] Create Directory\n[3] Change Directory\n[4] Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                listFiles();
                break;
            case 2:
                createDirectory();
                break;
            case 3:
                changeDirectory();
                break;
            case 4:
                cout << "Exiting program...\n";
                break;
            default:
                cout << "Invalid input. Please try again.\n";
        }
    } while (choice != 4);
}

int main() {
    mainMenu();
    return 0;
}
