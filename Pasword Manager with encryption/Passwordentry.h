#ifndef PASSWORDENTRY_H
#define PASSWORDENTRY_H

#include <iostream>
#include <string>
using namespace std;

// ============================================================
// CLASS: PasswordEntry
// BASE class for one saved password record
// Holds: website, username, encrypted password, category
// Child classes (BasicEntry, SecureEntry) add more features
// ============================================================

class PasswordEntry {

protected:
    string website;        // e.g. "facebook.com"
    string username;       // e.g. "john@gmail.com"
    string encryptedPass;  // password AFTER encryption
    string category;       // e.g. "Social", "Banking"

public:

    PasswordEntry() {
        website = username = encryptedPass = category = "";
    }

    PasswordEntry(string w, string u, string ep, string cat) {
        website = w;
        username = u;
        encryptedPass = ep;
        category = cat;
    }

    // Getters
    string getWebsite() { return website; }
    string getUsername() { return username; }
    string getEncPass() { return encryptedPass; }
    string getCategory() { return category; }

    // Setters
    void setWebsite(string w) { website = w; }
    void setUsername(string u) { username = u; }
    void setEncPass(string ep) { encryptedPass = ep; }
    void setCategory(string c) { category = c; }

    // Child classes must write their own display
    virtual void display(string decryptedPass) = 0;
};

#endif
