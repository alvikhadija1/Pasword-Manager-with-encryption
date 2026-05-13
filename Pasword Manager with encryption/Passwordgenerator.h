#ifndef PASSWORDGENERATOR_H
#define PASSWORDGENERATOR_H

#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

// ============================================================
// CLASS: PasswordGenerator
// Generates a random strong password
// Also checks how strong any given password is
// ============================================================

class PasswordGenerator {

private:
    int  length;      // how many characters long
    bool useSymbols;  // include !@#$ etc.
    bool useNumbers;  // include 0-9

public:

    PasswordGenerator(int len, bool sym, bool num) {
        length = len;
        useSymbols = sym;
        useNumbers = num;
    }

    // Builds a random password from allowed characters
    string generate() {

        // Start with all letters
        string chars = "abcdefghijklmnopqrstuvwxyz"
            "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

        if (useNumbers) chars += "0123456789";
        if (useSymbols) chars += "!@#$%^&*";

        srand(time(0));  // seed with current time for true randomness

        string pass = "";
        for (int i = 0; i < length; i++) {
            int idx = rand() % chars.length();  // random position
            pass += chars[idx];               // pick that character
        }

        return pass;
    }

    // Checks password strength: Weak / Medium / Strong
    string checkStrength(string pass) {

        bool hasUpper = false;
        bool hasLower = false;
        bool hasNum = false;
        bool hasSym = false;

        for (int i = 0; i < pass.length(); i++) {
            if (pass[i] >= 'A' && pass[i] <= 'Z') hasUpper = true;
            if (pass[i] >= 'a' && pass[i] <= 'z') hasLower = true;
            if (pass[i] >= '0' && pass[i] <= '9') hasNum = true;
            if (pass[i] == '!' || pass[i] == '@' ||
                pass[i] == '#' || pass[i] == '$') hasSym = true;
        }

        // Score = how many types of characters are present (max 4)
        int score = hasUpper + hasLower + hasNum + hasSym;

        if (pass.length() < 6 || score <= 1) return "Weak";
        if (pass.length() < 10 || score == 2) return "Medium";
        return "Strong";
    }
};

#endif
