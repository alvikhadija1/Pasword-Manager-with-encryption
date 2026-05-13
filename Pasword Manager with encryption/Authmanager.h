#ifndef AUTHMANAGER_H
#define AUTHMANAGER_H

#include "User.h"

// ============================================================
// CLASS: AuthManager
// Controls who can access the vault
//
// HAS-A User ? the person trying to log in
//
// Gives 3 attempts to enter correct master password
// If all fail ? program closes
// ============================================================

class AuthManager {

private:
    User currentUser;  // HAS-A User (composition)
    int  attempts;     // attempts remaining
    bool loggedIn;     // is someone logged in right now?

public:

    AuthManager(User u) {
        currentUser = u;
        attempts = 3;
        loggedIn = false;
    }

    // ?? LOGIN ????????????????????????????????????????????????
    // Ask for master password, allow 3 tries
    // Returns true if correct, false if all attempts used
    bool login() {

        string entered;

        cout << "\n  ===========================" << endl;
        cout << "     PASSWORD MANAGER LOGIN  " << endl;
        cout << "  ===========================" << endl;

        while (attempts > 0) {

            cout << "\n  Enter Master Password ("
                << attempts << " attempts left): ";
            cin >> entered;

            if (entered == currentUser.getMasterPass()) {
                loggedIn = true;
                cout << "\n  Login Successful! Welcome, "
                    << currentUser.getName() << "!\n";
                return true;
            }
            else {
                attempts--;
                if (attempts > 0)
                    cout << "  Wrong password! Try again.\n";
            }
        }

        cout << "\n  Too many wrong attempts. Access DENIED.\n";
        return false;
    }

    void logout() {
        loggedIn = false;
        cout << "\n  Logged out. Goodbye!\n";
    }

    bool isAuthenticated() { return loggedIn; }

    // ?? CHANGE PASSWORD ??????????????????????????????????????
    // Verify current password first, then set new one
    void changePassword() {

        string current, newPass, confirm;

        cout << "\n  Current password: "; cin >> current;

        if (current != currentUser.getMasterPass()) {
            cout << "  Wrong current password!\n";
            return;
        }

        cout << "  New password    : "; cin >> newPass;
        cout << "  Confirm         : "; cin >> confirm;

        if (newPass == confirm) {
            currentUser.setMasterPass(newPass);
            cout << "  Password changed!\n";
        }
        else {
            cout << "  Passwords do not match!\n";
        }
    }

    // Return master password so FileManager can save it
    string getMasterPass() {
        return currentUser.getMasterPass();
    }
};

#endif
