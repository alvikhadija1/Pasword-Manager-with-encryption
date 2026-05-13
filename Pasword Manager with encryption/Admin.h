#ifndef ADMIN_H
#define ADMIN_H

#include "Person.h"
#include <fstream>

// ============================================================
// CLASS: Admin
// INHERITS from Person  (Admin IS-A Person)
// Admin has special powers: can reset the vault, view all users
// It adds: adminCode and accessLevel on top of Person data
// ============================================================

class Admin : public Person {

private:
    string adminCode;    // special code only admin knows
    int    accessLevel;  // 1=low  2=medium  3=full

public:

    // Default constructor
    Admin() : Person() {
        adminCode = "ADMIN123";
        accessLevel = 3;
    }

    // Parameterized constructor
    Admin(string n, string e, string p, string code, int level)
        : Person(n, e, p) {
        adminCode = code;
        accessLevel = level;
    }

    string getAdminCode() { return adminCode; }
    int    getAccessLevel() { return accessLevel; }

    // Wipes the vault.txt file completely
    // ios::trunc = delete all existing content
    void resetVault() {
        ofstream file("vault.txt", ios::trunc);
        file.close();
        cout << "  [Admin] Vault has been reset.\n";
    }

    void displayInfo() {
        cout << "  Admin Name   : " << name << endl;
        cout << "  Access Level : " << accessLevel << endl;
    }
};

#endif
