#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "Vault.h"
#include <fstream>

// ============================================================
// CLASS: FileManager
// Saves and loads all vault data to/from files on disk
//
// HAS-A relationship with Vault (works on vault's data)
//
// vault.txt  ? stores all encrypted passwords
//              one line per entry:
//              website|username|encryptedPass|category|notes
//
// config.txt ? stores the master password
// ============================================================

class FileManager {

private:
    string vaultFile;   // "vault.txt"
    string configFile;  // "config.txt"

public:

    FileManager() {
        vaultFile = "vault.txt";
        configFile = "config.txt";
    }

    // ?? SAVE VAULT ???????????????????????????????????????????
    // Write every entry to vault.txt
    // Fields separated by | on each line
    void saveVault(Vault& vault) {

        ofstream file(vaultFile);   // open file for writing

        if (!file) {
            cout << "  Error opening vault.txt for saving!\n";
            return;
        }

        for (int i = 0; i < vault.getCount(); i++) {
            BasicEntry e = vault.getEntry(i);
            file << e.getWebsite() << "|"
                << e.getUsername() << "|"
                << e.getEncPass() << "|"
                << e.getCategory() << "|"
                << e.getNotes() << "\n";
        }

        file.close();
        cout << "\n  Vault saved successfully.\n";
    }

    // ?? LOAD VAULT ???????????????????????????????????????????
    // Read vault.txt line by line and fill vault with entries
    // Split each line on | to extract the 5 fields
    void loadVault(Vault& vault) {

        ifstream file(vaultFile);   // open file for reading

        if (!file) return;          // file doesn't exist yet — OK

        string line;

        while (getline(file, line)) {   // read one line at a time

            if (line.empty()) continue;

            // find() locates the position of each | separator
            int p1 = line.find('|');
            int p2 = line.find('|', p1 + 1);
            int p3 = line.find('|', p2 + 1);
            int p4 = line.find('|', p3 + 1);

            // substr(start, length) cuts out each field
            string website = line.substr(0, p1);
            string username = line.substr(p1 + 1, p2 - p1 - 1);
            string encPass = line.substr(p2 + 1, p3 - p2 - 1);
            string category = line.substr(p3 + 1, p4 - p3 - 1);
            string notes = line.substr(p4 + 1);

            BasicEntry e(website, username, encPass, category, notes);
            vault.addDirect(e);
        }

        file.close();
    }

    // ?? SAVE MASTER PASSWORD ?????????????????????????????????
    // Write master password to config.txt
    void saveMasterPass(string pass) {
        ofstream file(configFile);
        if (file) {
            file << pass;
            file.close();
        }
    }

    // ?? LOAD MASTER PASSWORD ?????????????????????????????????
    // Read master password from config.txt
    // First-time users get "admin" as default
    string loadMasterPass() {
        ifstream file(configFile);
        if (!file) return "admin";   // file not found ? use default

        string pass;
        getline(file, pass);
        file.close();
        return pass;
    }
};

#endif
