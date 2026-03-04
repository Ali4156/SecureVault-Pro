#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <iomanip>
#include <sstream>

using namespace std;

const int MAX_ATTEMPTS = 3;
const string LOG_FILE = "activity.log";

string generateKey(const string& password) {
    string key = password;
    while (key.length() < 16)
        key += password;
    return key.substr(0, 16);
}

string getTimestamp() {
    time_t now = time(nullptr);
    tm localTime;

#ifdef _WIN32
    localtime_s(&localTime, &now);
#else
    localtime_r(&now, &localTime);
#endif

    stringstream ss;
    ss << 1900 + localTime.tm_year << "-"
        << setw(2) << setfill('0') << localTime.tm_mon + 1 << "-"
        << setw(2) << setfill('0') << localTime.tm_mday << " "
        << setw(2) << setfill('0') << localTime.tm_hour << ":"
        << setw(2) << setfill('0') << localTime.tm_min << ":"
        << setw(2) << setfill('0') << localTime.tm_sec;

    return ss.str();
}

void logActivity(const string& action) {
    ofstream logFile(LOG_FILE, ios::app);
    if (logFile.is_open()) {
        logFile << "[" << getTimestamp() << "] " << action << endl;
        logFile.close();
    }
}

void processFile(const string& inputFile, const string& outputFile, const string& password) {
    ifstream inFile(inputFile, ios::binary);
    ofstream outFile(outputFile, ios::binary);

    if (!inFile.is_open()) {
        cout << "Error: Cannot open input file.\n";
        return;
    }

    string key = generateKey(password);
    char ch;
    int i = 0;

    while (inFile.get(ch)) {
        ch = ch ^ key[i % key.length()];
        outFile.put(ch);
        i++;
    }

    inFile.close();
    outFile.close();
}

void showBanner() {
    cout << "\n=====================================\n";
    cout << "          SecureVault Pro\n";
    cout << "=====================================\n";
}

bool authenticate() {
    string masterPassword = "secure123";
    string input;
    int attempts = 0;

    while (attempts < MAX_ATTEMPTS) {
        cout << "Enter Master Password: ";
        cin >> input;

        if (input == masterPassword)
            return true;

        attempts++;
        cout << "Wrong password! Attempts left: "
            << MAX_ATTEMPTS - attempts << endl;
    }

    cout << "System Locked.\n";
    logActivity("Failed login attempt - System Locked");
    return false;
}

int main() {

    showBanner();

    if (!authenticate())
        return 0;

    int choice;
    string filename, password;

    cout << "\n1. Encrypt File\n";
    cout << "2. Decrypt File\n";
    cout << "Enter choice: ";
    cin >> choice;

    cout << "Enter file name: ";
    cin >> filename;

    cout << "Enter encryption password: ";
    cin >> password;

    if (choice == 1) {
        processFile(filename, "encrypted_" + filename, password);
        cout << "File Encrypted Successfully.\n";
        logActivity("Encrypted file: " + filename);
    }
    else if (choice == 2) {
        processFile(filename, "decrypted_" + filename, password);
        cout << "File Decrypted Successfully.\n";
        logActivity("Decrypted file: " + filename);
    }
    else {
        cout << "Invalid Choice.\n";
    }

    cout << "\nThank you for using SecureVault Pro.\n";
    return 0;
}