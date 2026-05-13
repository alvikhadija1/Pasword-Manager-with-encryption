#ifndef CAESARCIPHER_H
#define CAESARCIPHER_H

#include "Cipher.h"

// ============================================================
// CLASS: CaesarCipher
// INHERITS from Cipher  (CaesarCipher IS-A Cipher)
//
// HOW IT WORKS (very simple idea):
//   Every letter is SHIFTED forward by a fixed number (shift)
//
//   ENCRYPT example (shift = 7):
//     'a' + 7 = 'h'
//     'b' + 7 = 'i'
//     'z' + 7 = 'g'  (wraps around using % 26)
//
//   DECRYPT example (shift = 7):
//     'h' - 7 = 'a'
//     'i' - 7 = 'b'
//     'g' - 7 = 'z'  (wraps back)
//
//   Numbers shift within 0-9 using % 10
//   Symbols like @, ! are left unchanged
// ============================================================

class CaesarCipher : public Cipher {

private:
    int shift;  // how many positions to move each letter

public:

    // Constructor — sets shift amount and name
    CaesarCipher(int s) : Cipher("Caesar Cipher") {
        shift = s;
    }

    // ENCRYPT: shift every character FORWARD by 'shift'
    string encrypt(string text) {

        string result = "";  // will hold the scrambled text

        for (int i = 0; i < text.length(); i++) {

            char c = text[i];  // current character

            if (c >= 'a' && c <= 'z') {
                // lowercase letter: shift forward, wrap with % 26
                result += (char)(((c - 'a' + shift) % 26) + 'a');
            }
            else if (c >= 'A' && c <= 'Z') {
                // uppercase letter: same logic
                result += (char)(((c - 'A' + shift) % 26) + 'A');
            }
            else if (c >= '0' && c <= '9') {
                // number: shift within 0-9
                result += (char)(((c - '0' + shift) % 10) + '0');
            }
            else {
                // symbol: leave as is
                result += c;
            }
        }

        return result;
    }

    // DECRYPT: shift every character BACKWARD by 'shift'
    // +26 is added before subtracting to avoid negative numbers
    string decrypt(string text) {

        string result = "";

        for (int i = 0; i < text.length(); i++) {

            char c = text[i];

            if (c >= 'a' && c <= 'z') {
                result += (char)(((c - 'a' - shift + 26) % 26) + 'a');
            }
            else if (c >= 'A' && c <= 'Z') {
                result += (char)(((c - 'A' - shift + 26) % 26) + 'A');
            }
            else if (c >= '0' && c <= '9') {
                result += (char)(((c - '0' - shift + 10) % 10) + '0');
            }
            else {
                result += c;
            }
        }

        return result;
    }
};

#endif
