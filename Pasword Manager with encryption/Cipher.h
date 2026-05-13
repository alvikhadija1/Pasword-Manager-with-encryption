#ifndef CIPHER_H
#define CIPHER_H

#include <string>
using namespace std;

// ============================================================
// CLASS: Cipher
// This is the BASE (parent) class for all encryption types
// It just defines WHAT encrypt and decrypt should do
// The actual HOW is left to child classes (Caesar, Vigenere)
// = 0 means pure virtual — Cipher alone cannot be created
// ============================================================

class Cipher {

protected:
    string cipherName;  // name of the encryption method

public:

    Cipher() {
        cipherName = "Unknown";
    }

    Cipher(string name) {
        cipherName = name;
    }

    string getName() { return cipherName; }

    // Every child cipher MUST write its own encrypt and decrypt
    virtual string encrypt(string text) = 0;
    virtual string decrypt(string text) = 0;
};

#endif
