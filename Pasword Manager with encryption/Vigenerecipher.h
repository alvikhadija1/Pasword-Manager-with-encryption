#ifndef VIGENERECIPHER_H
#define VIGENERECIPHER_H

#include "Cipher.h"

// ============================================================
// CLASS: VigenereCipher
// INHERITS from Cipher  (VigenereCipher IS-A Cipher)
//
// HOW IT WORKS:
//   Like Caesar but smarter — instead of ONE fixed shift,
//   each letter gets a DIFFERENT shift based on a keyword
//
//   Example: keyword = "key",  text = "hello"
//     h shifted by k(10) = r
//     e shifted by e(4)  = i
//     l shifted by y(24) = j
//     l shifted by k(10) = v   (keyword repeats)
//     o shifted by e(4)  = s
//   Result: "rijvs"
//
//   Decrypt just does the reverse shifts using same keyword
// ============================================================

class VigenereCipher : public Cipher {

private:
    string keyword;  // the word used as shifting guide

public:

    VigenereCipher(string kw) : Cipher("Vigenere Cipher") {
        keyword = kw;
    }

    string encrypt(string text) {

        string result = "";
        int keyLen = keyword.length();
        int ki = 0;   // index into keyword (resets via %)

        for (int i = 0; i < text.length(); i++) {

            char c = text[i];

            if (c >= 'a' && c <= 'z') {
                int s = keyword[ki % keyLen] - 'a';  // shift amount from keyword letter
                result += (char)(((c - 'a' + s) % 26) + 'a');
                ki++;
            }
            else if (c >= 'A' && c <= 'Z') {
                int s = keyword[ki % keyLen] - 'a';
                result += (char)(((c - 'A' + s) % 26) + 'A');
                ki++;
            }
            else {
                result += c;  // symbols/numbers unchanged
            }
        }

        return result;
    }

    string decrypt(string text) {

        string result = "";
        int keyLen = keyword.length();
        int ki = 0;

        for (int i = 0; i < text.length(); i++) {

            char c = text[i];

            if (c >= 'a' && c <= 'z') {
                int s = keyword[ki % keyLen] - 'a';
                result += (char)(((c - 'a' - s + 26) % 26) + 'a');
                ki++;
            }
            else if (c >= 'A' && c <= 'Z') {
                int s = keyword[ki % keyLen] - 'a';
                result += (char)(((c - 'A' - s + 26) % 26) + 'A');
                ki++;
            }
            else {
                result += c;
            }
        }

        return result;
    }
};

#endif
