#ifndef BASICENTRY_H
#define BASICENTRY_H

#include "PasswordEntry.h"

// ============================================================
// CLASS: BasicEntry
// INHERITS from PasswordEntry  (BasicEntry IS-A PasswordEntry)
// Used for normal website passwords (social media, email etc.)
// Adds one extra field: notes (an optional reminder)
// ============================================================

class BasicEntry : public PasswordEntry {

private:
    string notes;  // optional note e.g. "work account"

public:

    BasicEntry() : PasswordEntry() {
        notes = "";
    }

    BasicEntry(string w, string u, string ep, string cat, string n)
        : PasswordEntry(w, u, ep, cat) {
        notes = n;
    }

    string getNotes() { return notes; }
    void   setNotes(string n) { notes = n; }

    // Show all entry details on screen
    // decryptedPass is passed in from Vault after decrypting
    void display(string decryptedPass) {
        cout << "  Website  : " << website << endl;
        cout << "  Username : " << username << endl;
        cout << "  Password : " << decryptedPass << endl;
        cout << "  Category : " << category << endl;
        if (notes != "")
            cout << "  Notes    : " << notes << endl;
        cout << "  --------------------------------" << endl;
    }
};

#endif
