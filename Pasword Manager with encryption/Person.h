#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include <string>
using namespace std;

// ============================================================
// CLASS: Person
// This is the BASE (parent) class for User and Admin
// It holds basic info that every person has: name, email, phone
// protected = child classes (User, Admin) can use these directly
// ============================================================

class Person {

protected:
    string name;
    string email;
    string phoneNo;

public:

    // Default constructor — sets empty values
    Person() {
        name = "";
        email = "";
        phoneNo = "";
    }

    // Parameterized constructor — sets values when object is created
    Person(string n, string e, string p) {
        name = n;
        email = e;
        phoneNo = p;
    }

    // Getter functions — return the stored values
    string getName() { return name; }
    string getEmail() { return email; }
    string getPhone() { return phoneNo; }

    // Setter functions — allow changing values later
    void setName(string n) { name = n; }
    void setEmail(string e) { email = e; }
    void setPhone(string p) { phoneNo = p; }

    // virtual = child classes will override this with their own version
    // = 0 means this class cannot be created on its own (abstract)
    virtual void displayInfo() = 0;
};

#endif
