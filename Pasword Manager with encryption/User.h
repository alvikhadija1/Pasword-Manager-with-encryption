#ifndef USER_H
#define USER_H

#include "Person.h"

// ============================================================
// CLASS: User
// INHERITS from Person  (User IS-A Person)
// A User is a regular person who logs in and uses the vault
// It adds: masterPassword and userID on top of Person data
// ============================================================

class User : public Person {

private:
    string masterPassword;  // the one password that unlocks the vault
    int    userID;          // unique number to identify the user

public:

    // Default constructor
    User() : Person() {
        masterPassword = "admin";  // default password on first run
        userID = 1;
    }

    // Parameterized constructor
    // : Person(n, e, p) calls the Person constructor first
    User(string n, string e, string p, string pass, int id)
        : Person(n, e, p) {
        masterPassword = pass;
        userID = id;
    }

    // Getters
    string getMasterPass() { return masterPassword; }
    int    getUserID() { return userID; }

    // Setter — to change master password
    void setMasterPass(string p) { masterPassword = p; }

    // Override Person's displayInfo with User-specific details
    void displayInfo() {
        cout << "  Name    : " << name << endl;
        cout << "  Email   : " << email << endl;
        cout << "  User ID : " << userID << endl;
    }
};

#endif
