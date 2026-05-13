// Include all class header files
#include "Person.h"
#include "User.h"
#include "Admin.h"
#include "Cipher.h"
#include "Ceasercipher.h"
#include "Vigenerecipher.h"
#include "Passwordentry.h"
#include "Basicentry.h"
#include "Secureentry.h"
#include "Passwordgenerator.h"
#include "Vault.h"
#include "Authmanager.h"
#include "Filemanager.h"

#include <iostream>
using namespace std;

// ── Print the main menu ──────────────────────────────────────
void showMenu() {
    cout << "\n  ================================" << endl;
    cout << "       PASSWORD MANAGER MENU     " << endl;
    cout << "  ================================" << endl;
    cout << "  1.  Add New Password" << endl;
    cout << "  2.  View All Passwords" << endl;
    cout << "  3.  Search by Website" << endl;
    cout << "  4.  Delete a Password" << endl;
    cout << "  5.  Generate Strong Password" << endl;
    cout << "  6.  Change Master Password" << endl;
    cout << "  7.  Save & Exit" << endl;
    cout << "  ================================" << endl;
    cout << "  Your choice: ";
}

// ── Main program ─────────────────────────────────────────────
int main() {

    // STEP 1 — Create FileManager (handles vault.txt & config.txt)
    FileManager fileManager;

    // STEP 2 — Load master password from config.txt
    //          Returns "admin" if file doesn't exist yet
    string savedPass = fileManager.loadMasterPass();

    // STEP 3 — Create a User with that master password
    User currentUser("Tehreem", "tehreem@email.com",
        "0300-0000000", savedPass, 1);

    // STEP 4 — Create AuthManager with that User
    //          AuthManager will handle login
    AuthManager auth(currentUser);

    // STEP 5 — Login check (3 attempts allowed)
    if (!auth.login()) {
        cout << "\n  Program closed.\n";
        return 0;   // exit if login fails
    }

    // STEP 6 — Create empty Vault then load saved passwords
    Vault vault;
    fileManager.loadVault(vault);
    cout << "\n  Loaded " << vault.getCount()
        << " saved password(s).\n";

    // STEP 7 — Show menu and handle user choices
    int choice;

    do {
        showMenu();
        cin >> choice;

        if (choice == 1) {
            // Add a new password entry
            vault.addEntry();
        }
        else if (choice == 2) {
            // Show all saved passwords
            vault.showAll();
        }
        else if (choice == 3) {
            // Search for a specific website
            string site;
            cout << "\n  Enter website to search: ";
            cin >> site;
            vault.searchEntry(site);
        }
        else if (choice == 4) {
            // Delete a saved password
            string site;
            cout << "\n  Enter website to delete: ";
            cin >> site;
            vault.deleteEntry(site);
        }
        else if (choice == 5) {
            // Generate a random strong password
            // Parameters: length=14, useSymbols=true, useNumbers=true
            PasswordGenerator gen(14, true, true);
            string newPass = gen.generate();
            cout << "\n  Generated : " << newPass << endl;
            cout << "  Strength  : " << gen.checkStrength(newPass) << endl;
        }
        else if (choice == 6) {
            // Change the master password
            auth.changePassword();
            // Save new password to file right away
            fileManager.saveMasterPass(auth.getMasterPass());
        }
        else if (choice == 7) {
            // Save everything and exit
            fileManager.saveVault(vault);
            fileManager.saveMasterPass(auth.getMasterPass());
            cout << "\n  Goodbye! Passwords are safe.\n";
        }
        else {
            cout << "\n  Invalid choice. Please enter 1 to 7.\n";
        }

    } while (choice != 7);   // keep looping until user picks 7

    return 0;
}
