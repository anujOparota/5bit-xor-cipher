#include <iostream>
#include <unordered_map>
#include <string>
#include <cctype>
#include <limits>
#include <algorithm>
#include <vector>

using namespace std;

void buildMaps(unordered_map<char, string> &enc,
               unordered_map<string, char> &dec) {

    enc[' '] = "00000"; dec["00000"] = ' ';

    for (int i = 0; i < 26; ++i) {
        char ch = 'a' + i;
        int val = i + 1; // a=1 .. z=26
        string bin;
        for (int b = 4; b >= 0; --b) bin.push_back(((val >> b) & 1) ? '1' : '0');
        enc[ch] = bin;
        dec[bin] = ch;
    }

    enc['.'] = "11100"; dec["11100"] = '.';
    enc[','] = "11101"; dec["11101"] = ',';
    enc['"'] = "11110"; dec["11110"] = '"';
    enc['?'] = "11111"; dec["11111"] = '?';
}

static inline void ltrim(string &s) {
    s.erase(s.begin(), find_if(s.begin(), s.end(),
                               [](unsigned char ch){ return !isspace(ch); }));
}
static inline void rtrim(string &s) {
    s.erase(find_if(s.rbegin(), s.rend(),
                    [](unsigned char ch){ return !isspace(ch); }).base(), s.end());
}
static inline void trim(string &s) { ltrim(s); rtrim(s); }

string to5bit(int v) {
    string s;
    for (int b = 4; b >= 0; --b) s.push_back(((v >> b) & 1) ? '1' : '0');
    return s;
}

bool buildKeyBlocks(const string &key, vector<string> &keyBlocks) {
    keyBlocks.clear();
    if (key.empty()) return false;
    for (unsigned char c : key) {
        int val = static_cast<int>(c) & 0x1F;
        keyBlocks.push_back(to5bit(val));
    }
    return !keyBlocks.empty();
}

string xor5(const string &a, const string &b) {
    string r;
    r.resize(5);
    for (int i = 0; i < 5; ++i) r[i] = (a[i] == b[i]) ? '0' : '1';
    return r;
}

string encryptWithKey(const string &plaintext,
                      const unordered_map<char, string> &enc,
                      const vector<string> &keyBlocks) {
    if (keyBlocks.empty()) return "";
    string cipher;
    cipher.reserve(plaintext.size() * 5);
    size_t k = 0;
    for (char ch : plaintext) {
        if (isupper(static_cast<unsigned char>(ch))) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        auto it = enc.find(ch);
        if (it == enc.end()) {
            cout << "Error: invalid character encountered during encryption: '" << ch << "'\n";
            return "";
        }
        string plainBlock = it->second;
        const string &keyBlock = keyBlocks[k % keyBlocks.size()];
        string cblock = xor5(plainBlock, keyBlock);
        cipher += cblock;
        ++k;
    }
    return cipher;
}

bool sanitizeCipherInput(const string &raw, string &cleaned) {
    cleaned.clear();
    for (char c : raw) {
        if (isspace(static_cast<unsigned char>(c))) continue;
        if (c != '0' && c != '1') return false;
        cleaned.push_back(c);
    }
    return true;
}

string decryptWithKey(const string &cipher,
                      const unordered_map<string, char> &dec,
                      const vector<string> &keyBlocks) {
    if (cipher.length() % 5 != 0) {
        cout << "Error: cipher length must be a multiple of 5 bits.\n";
        return "";
    }
    if (keyBlocks.empty()) return "";

    string plain;
    plain.reserve(cipher.length() / 5);
    size_t keyIndex = 0;
    for (size_t i = 0; i < cipher.length(); i += 5) {
        string cblock = cipher.substr(i, 5);
        const string &kb = keyBlocks[keyIndex % keyBlocks.size()];
        string pblock = xor5(cblock, kb);
        auto it = dec.find(pblock);
        if (it == dec.end()) {
            cout << "Error: after XOR produced an unmapped 5-bit block: " << pblock << "\n";
            cout << "This usually means the chosen key is incompatible for this ciphertext; try a different key.\n";
            return "";
        }
        plain.push_back(it->second);
        ++keyIndex;
    }
    return plain;
}

int main() {
    unordered_map<char, string> enc;
    unordered_map<string, char> dec;
    buildMaps(enc, dec);

    cout << "5-bit XOR-masked cipher (lowercase a-z, space, . , , , \" , ?)\n";
    cout << "Key is any text string;\n";

    while (true) {
        cout << "\n===== MENU =====\n";
        cout << "1. Encrypt\n";
        cout << "2. Decrypt\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";

        string line;
        if (!getline(cin, line)) { cout << "\nInput closed. Exiting.\n"; break; }
        trim(line);
        if (line.empty()) { cout << "No input. Try again.\n"; continue; }

        int choice = 0;
        try {
            size_t idx; choice = stoi(line, &idx); if (idx != line.size()) throw 0;
        } catch (...) { cout << "Invalid choice. Enter 1, 2, or 3.\n"; continue; }

        if (choice == 1) {
            cout << "Enter plaintext (allowed: a-z, space, . , , \" , ?). Uppercase will be lowercased.\n";
            string plaintext;
            if (!getline(cin, plaintext)) { cout << "Input error. Returning to menu.\n"; continue; }

            cout << "Enter secret key (non-empty): ";
            string key;
            if (!getline(cin, key)) { cout << "Input error. Returning to menu.\n"; continue; }
            trim(key);
            if (key.empty()) { cout << "Error: key cannot be empty.\n"; continue; }

            vector<string> keyBlocks;
            buildKeyBlocks(key, keyBlocks);

            string cipher = encryptWithKey(plaintext, enc, keyBlocks);
            if (!cipher.empty()) cout << "Encrypted output:\n" << cipher << "\n";

        } else if (choice == 2) {
            cout << "Enter binary cipher (you may include spaces; only 0/1 accepted):\n";
            string raw;
            if (!getline(cin, raw)) { cout << "Input error. Returning to menu.\n"; continue; }
            string cleaned;
            if (!sanitizeCipherInput(raw, cleaned)) {
                cout << "Error: cipher must contain only '0', '1', and whitespace.\n";
                continue;
            }

            cout << "Enter secret key (must be the same key used for encryption): ";
            string key;
            if (!getline(cin, key)) { cout << "Input error. Returning to menu.\n"; continue; }
            trim(key);
            if (key.empty()) { cout << "Error: key cannot be empty.\n"; continue; }
            vector<string> keyBlocks;
            buildKeyBlocks(key, keyBlocks);

            string plain = decryptWithKey(cleaned, dec, keyBlocks);
            if (!plain.empty()) cout << "Decrypted output:\n" << plain << "\n";

        } else if (choice == 3) {
            cout << "Program closed.\n";
            break;
        } else {
            cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}