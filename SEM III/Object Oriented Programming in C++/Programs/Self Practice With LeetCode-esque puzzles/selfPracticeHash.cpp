
#include <iostream>
#include <fstream>
#include <random>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <cstdio>
#include <limits>
#include <stdexcept>

using namespace std;

class Cipher {
private:
    mt19937 gen;

public:
    Cipher() : gen(random_device{}()) {}

    int generateKey() {
        uniform_int_distribution<int> dist(1, 94);
        return dist(gen);
    }

    string encrypt(string text, vector<int>& keys) {
        string result;
        keys.clear();

        for (unsigned char ch : text) {
            int key = generateKey();
            keys.push_back(key);

            if (ch >= 32 && ch <= 126) {
                ch = 32 + (ch - 32 + key) % 95;
            }

            result += static_cast<char>(ch);
        }

        return result;
    }

    string decrypt(string text, const vector<int>& keys) {
        if (text.size() != keys.size())
            throw runtime_error("Invalid encryption key!");

        string result;

        for (size_t i = 0; i < text.size(); i++) {
            unsigned char ch = text[i];
            int key = keys[i];

            if (key < 1 || key > 94)
                throw runtime_error("Invalid key!");

            if (ch >= 32 && ch <= 126) {
                ch = 32 + (ch - 32 + 95 - key) % 95;
            }

            result += static_cast<char>(ch);
        }

        return result;
    }

    string generatePassword(int length) {
        const string characters =
            "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
            "abcdefghijklmnopqrstuvwxyz"
            "0123456789"
            "!@#$%^&*()-_=+[]{}?";

        string password;

        uniform_int_distribution<int> dist(
            0, static_cast<int>(characters.size()) - 1
        );

        for (int i = 0; i < length; i++) {
            password += characters[dist(gen)];
        }

        return password;
    }

    string toHex(string text) {
        stringstream ss;

        for (unsigned char ch : text) {
            ss << hex << setw(2) << setfill('0')
               << static_cast<int>(ch);
        }

        return ss.str();
    }

    string fromHex(string text) {
        if (text.size() % 2 != 0)
            throw runtime_error("Invalid hexadecimal data!");

        string result;

        for (size_t i = 0; i < text.size(); i += 2) {
            unsigned int value;

            stringstream ss;
            ss << hex << text.substr(i, 2);

            if (!(ss >> value) || value > 255)
                throw runtime_error("Invalid hexadecimal data!");

            result += static_cast<char>(value);
        }

        return result;
    }
};

struct PasswordRecord {
    string username;
    string encryptedPassword;
    vector<int> keys;
};

class PasswordManager {
private:
    string filename;
    Cipher cipher;

    vector<PasswordRecord> loadRecords() {
        vector<PasswordRecord> records;

        ifstream file(filename);

        if (!file)
            return records;

        string line;

        while (getline(file, line)) {
            try {
                stringstream ss(line);

                string usernameHex;
                string keyHex;
                string encryptedHex;

                if (!getline(ss, usernameHex, '|') ||
                    !getline(ss, keyHex, '|') ||
                    !getline(ss, encryptedHex, '|')) {
                    continue;
                }

                string username = cipher.fromHex(usernameHex);
                string encrypted = cipher.fromHex(encryptedHex);

                if (keyHex.size() % 2 != 0)
                    continue;

                vector<int> keys;

                for (size_t i = 0; i < keyHex.size(); i += 2) {
                    unsigned int key;
                    stringstream ks;

                    ks << hex << keyHex.substr(i, 2);

                    if (!(ks >> key) || key < 1 || key > 94)
                        throw runtime_error("Invalid key");

                    keys.push_back(static_cast<int>(key));
                }

                if (keys.size() != encrypted.size())
                    continue;

                records.push_back({
                    username,
                    encrypted,
                    keys
                });
            }
            catch (...) {
                continue;
            }
        }

        return records;
    }

    void saveRecords(const vector<PasswordRecord>& records) {
        string tempFile = filename + ".tmp";

        ofstream file(tempFile, ios::trunc);

        if (!file)
            throw runtime_error("Cannot create file!");

        for (const auto& record : records) {
            stringstream ss;

            for (int key : record.keys) {
                ss << hex << setw(2) << setfill('0') << key;
            }

            file << cipher.toHex(record.username) << "|"
                 << ss.str() << "|"
                 << cipher.toHex(record.encryptedPassword)
                 << "\n";
        }

        file.close();

        if (!file)
            throw runtime_error("File writing failed!");

        if (remove(filename.c_str()) != 0) {
            ifstream check(filename);

            if (check.good()) {
                check.close();
                remove(tempFile.c_str());
                throw runtime_error("Cannot replace old file!");
            }
        }

        if (rename(tempFile.c_str(), filename.c_str()) != 0)
            throw runtime_error("File rename failed!");
    }

public:
    PasswordManager(string file) {
        filename = file;
    }

    bool usernameExists(string username) {
        vector<PasswordRecord> records = loadRecords();

        for (const auto& record : records) {
            if (record.username == username)
                return true;
        }

        return false;
    }

    bool savePassword(string username, string password) {
        if (username.empty() || password.empty())
            return false;

        if (username.find('\n') != string::npos ||
            username.find('\r') != string::npos)
            return false;

        vector<PasswordRecord> records = loadRecords();

        for (const auto& record : records) {
            if (record.username == username)
                return false;
        }

        vector<int> keys;

        string encrypted = cipher.encrypt(password, keys);

        records.push_back({
            username,
            encrypted,
            keys
        });

        saveRecords(records);

        return true;
    }

    void viewPasswords() {
        vector<PasswordRecord> records = loadRecords();

        if (records.empty()) {
            cout << "\nNo records found!\n";
            return;
        }

        cout << "\n===== SAVED PASSWORDS =====\n";

        for (const auto& record : records) {
            cout << "\nUsername: " << record.username;

            cout << "\nPassword: "
                 << cipher.decrypt(
                        record.encryptedPassword,
                        record.keys
                    );

            cout << "\n-------------------------\n";
        }
    }

    void searchPassword(string username) {
        vector<PasswordRecord> records = loadRecords();

        for (const auto& record : records) {
            if (record.username == username) {
                cout << "\nUsername: " << record.username;

                cout << "\nPassword: "
                     << cipher.decrypt(
                            record.encryptedPassword,
                            record.keys
                        );

                cout << "\n";
                return;
            }
        }

        cout << "\nUsername not found!\n";
    }

    bool deletePassword(string username) {
        vector<PasswordRecord> records = loadRecords();

        for (auto it = records.begin(); it != records.end(); ++it) {
            if (it->username == username) {
                records.erase(it);
                saveRecords(records);
                return true;
            }
        }

        return false;
    }
};

class Application {
private:
    PasswordManager manager;

    const string MASTER_PASSWORD = "HelloLooser";

    bool authenticate() {
        string password;

        cout << "===== MASTER LOGIN =====\n";
        cout << "Enter master password: ";

        getline(cin, password);

        if (password == MASTER_PASSWORD) {
            cout << "\nLogin successful!\n";
            return true;
        }

        cout << "\nIncorrect password!\n";
        return false;
    }

    void showMenu() {
        cout << "\n===== PASSWORD CIPHER =====\n";
        cout << "1. Save Password\n";
        cout << "2. View Passwords\n";
        cout << "3. Search Password\n";
        cout << "4. Delete Password\n";
        cout << "5. Generate Password\n";
        cout << "6. Exit\n";
    }

public:
    Application() : manager("passwords.txt") {}

    void run() {
        if (!authenticate())
            return;

        int choice;

        while (true) {
            showMenu();

            cout << "\nEnter choice: ";

            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(
                    numeric_limits<streamsize>::max(), '\n'
                );

                cout << "Invalid input!\n";
                continue;
            }

            cin.ignore(
                numeric_limits<streamsize>::max(), '\n'
            );

            try {
                switch (choice) {

                    case 1: {
                        string username, password;

                        cout << "Enter username: ";
                        getline(cin, username);

                        cout << "Enter password: ";
                        getline(cin, password);

                        if (manager.savePassword(username, password))
                            cout << "\nPassword saved successfully!\n";
                        else
                            cout << "\nDuplicate username or invalid input!\n";

                        break;
                    }

                    case 2:
                        manager.viewPasswords();
                        break;

                    case 3: {
                        string username;

                        cout << "Enter username: ";
                        getline(cin, username);

                        manager.searchPassword(username);
                        break;
                    }

                    case 4: {
                        string username;

                        cout << "Enter username to delete: ";
                        getline(cin, username);

                        if (manager.deletePassword(username))
                            cout << "\nPassword deleted!\n";
                        else
                            cout << "\nUsername not found!\n";

                        break;
                    }

                    case 5: {
                        int length;

                        cout << "Enter password length: ";

                        if (!(cin >> length)) {
                            cin.clear();
                            cin.ignore(
                                numeric_limits<streamsize>::max(),
                                '\n'
                            );

                            cout << "Invalid length!\n";
                            break;
                        }

                        cin.ignore(
                            numeric_limits<streamsize>::max(),
                            '\n'
                        );

                        if (length < 1 || length > 128) {
                            cout << "Length must be 1-128.\n";
                            break;
                        }

                        Cipher generator;

                        cout << "\nGenerated Password: "
                             << generator.generatePassword(length)
                             << "\n";

                        break;
                    }

                    case 6:
                        cout << "\nExiting...\n";
                        return;

                    default:
                        cout << "\nInvalid choice!\n";
                }
            }
            catch (const exception& e) {
                cout << "\nError: " << e.what() << "\n";
            }
        }
    }
};

int main() {
    Application app;
    app.run();

    return 0;
}
