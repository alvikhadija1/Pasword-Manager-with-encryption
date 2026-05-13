#ifndef SECUREENTRY_H
#define SECUREENTRY_H

#include "PasswordEntry.h"

// ============================================================
// CLASS: SecureEntry
// INHERITS from PasswordEntry  (SecureEntry IS-A PasswordEntry)
// Used for critical accounts (banking, government etc.)
// Adds: a security PIN and a two-factor key for extra protection
// ============================================================

class SecureEntry : public PasswordEntry {

private:
    int    securityPin;   // 4-digit PIN for extra verification
    string twoFactorKey;  // backup 2FA recovery code

public:

    SecureEntry() : PasswordEntry() {
        securityPin = 0;
        twoFactorKey = "";
    }

    SecureEntry(string w, string u, string ep, string cat, int pin, string tfk)
        : PasswordEntry(w, u, ep, cat) {
        securityPin = pin;
        twoFactorKey = tfk;
    }

    // Returns true if the entered PIN matches stored PIN
    bool verifyPin(int enteredPin) {
        return (enteredPin == securityPin);
    }

    string getTwoFactorKey() { return twoFactorKey; }

    void display(string decryptedPass) {
        cout << "  [SECURE ENTRY]" << endl;
        cout << "  Website   : " << website << endl;
        cout << "  Username  : " << username << endl;
        cout << "  Password  : " << decryptedPass << endl;
        cout << "  Category  : " << category << endl;
        cout << "  2FA Key   : " << twoFactorKey << endl;
        cout << "  --------------------------------" << endl;
    }
};

#endif
