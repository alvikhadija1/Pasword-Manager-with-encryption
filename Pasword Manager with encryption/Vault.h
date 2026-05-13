#ifndef VAULT_H
#define VAULT_H

#include "BasicEntry.h"
#include "Ceasercipher.h"
#include <iostream>
using namespace std;

// ============================================================
// CLASS: Vault
// The "diary" that holds ALL saved password entries
//
// HAS-A BasicEntry array  ? stores up to 100 passwords
// HAS-A CaesarCipher      ? encrypts before saving,
//                           decrypts before showing
//
// This is COMPOSITION: Vault OWNS the cipher and entries
// ============================================================

class Vault {

private:
    BasicEntry   entries[100];  // array of password entries
    int          count;         // how many entries are stored
    CaesarCipher cipher;        // HAS-A cipher (shift = 7)

public:

    // Constructor — vault starts empty, cipher key is 7
    Vault() : cipher(7) {
        count = 0;
    }

    // ?? ADD ENTRY ????????????????????????????????????????????
    // Ask user for details ? encrypt password ? store in array
    void addEntry() {

        if (count >= 100) {
            cout << "\n  Vault is full!\n";
            return;
        }

        string website, username, password, category, notes;

        cout << "\n  ---- Add New Password ----" << endl;
        cout << "  Website   : "; cin >> website;
        cout << "  Username  : "; cin >> username;
        cout << "  Password  : "; cin >> password;
        cout << "  Category  : "; cin >> category;
        cout << "  Notes (hit enter to skip): ";
        cin.ignore();
        getline(cin, notes);

        // ENCRYPT before storing — plain password never saved
        string encrypted = cipher.encrypt(password);

        entries[count] = BasicEntry(website, username,
            encrypted, category, notes);
        count++;

        cout << "\n  Saved! (Encrypted as: " << encrypted << ")\n";
    }

    // ?? SHOW ALL ?????????????????????????????????????????????
    // Loop through entries, decrypt each password, then display
    void showAll() {

        if (count == 0) {
            cout << "\n  No passwords saved yet!\n";
            return;
        }

        cout << "\n  ======= YOUR PASSWORDS =======\n";

        for (int i = 0; i < count; i++) {
            cout << "\n  Entry #" << (i + 1) << endl;
            string decrypted = cipher.decrypt(entries[i].getEncPass());
            entries[i].display(decrypted);
        }
    }

    // ?? SEARCH ???????????????????????????????????????????????
    // Find entry by website name and show it
    void searchEntry(string website) {

        bool found = false;

        for (int i = 0; i < count; i++) {
            if (entries[i].getWebsite() == website) {
                cout << "\n  Found!\n";
                string decrypted = cipher.decrypt(entries[i].getEncPass());
                entries[i].display(decrypted);
                found = true;
            }
        }

        if (!found)
            cout << "\n  No entry found for: " << website << "\n";
    }

    // ?? DELETE ???????????????????????????????????????????????
    // Find entry by website ? remove it ? shift others left
    void deleteEntry(string website) {

        for (int i = 0; i < count; i++) {
            if (entries[i].getWebsite() == website) {

                // Shift everything after position i one step left
                for (int j = i; j < count - 1; j++) {
                    entries[j] = entries[j + 1];
                }

                count--;
                cout << "\n  Deleted: " << website << "\n";
                return;
            }
        }

        cout << "\n  Not found: " << website << "\n";
    }

    // ?? GETTERS (used by FileManager) ????????????????????????
    int          getCount() { return count; }
    BasicEntry   getEntry(int i) { return entries[i]; }
    CaesarCipher getCipher() { return cipher; }

    // Add entry directly without asking (used when loading file)
    void addDirect(BasicEntry e) {
        if (count < 100) {
            entries[count] = e;
            count++;
        }
    }
};

#endif
