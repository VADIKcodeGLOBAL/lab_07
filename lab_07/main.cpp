/*
 * Lab Work: Binary File Data Structures
 * Variant 19:
 * The components of binary file F are integers.
 * Write to new binary file F1 all numbers from F divisible by 5,
 * and to new binary file F2 all negative numbers from F divisible by 3.
 */

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>

 // ─── Utilities ───────────────────────────────────────────────────────────────

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// ─── File Operations ─────────────────────────────────────────────────────────

bool fileExists(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    return f.good();
}

bool handleExistingFile(const std::string& filename) {
    std::cout << "\nFile \"" << filename << "\" already exists.\n";
    std::cout << "Choose an action:\n";
    std::cout << "  1 - Rename the old file and create a new one\n";
    std::cout << "  2 - Delete the old file and create a new one\n";
    std::cout << "Your choice: ";

    int choice = 0;
    std::cin >> choice;
    clearInput();

    if (choice == 1) {
        std::cout << "Enter a new name for the old file: ";
        std::string newName;
        std::getline(std::cin, newName);
        if (std::rename(filename.c_str(), newName.c_str()) != 0) {
            std::cerr << "Error: could not rename the file.\n";
            return false;
        }
        std::cout << "File renamed to \"" << newName << "\".\n";
    }
    else if (choice == 2) {
        if (std::remove(filename.c_str()) != 0) {
            std::cerr << "Error: could not delete the file.\n";
            return false;
        }
        std::cout << "Old file deleted.\n";
    }
    else {
        std::cerr << "Invalid choice. Operation cancelled.\n";
        return false;
    }
    return true;
}

bool fillBinaryFile(const std::string& filename) {
    std::ofstream fout(filename, std::ios::binary);
    if (!fout) {
        std::cerr << "Error: could not create file \"" << filename << "\".\n";
        return false;
    }

    std::cout << "\nFilling file \"" << filename << "\".\n";
    std::cout << "Enter the number of integers: ";
    int n = 0;
    std::cin >> n;
    clearInput();

    if (n <= 0) {
        std::cerr << "The count must be greater than 0.\n";
        return false;
    }

    std::cout << "Enter " << n << " integers:\n";
    for (int i = 0; i < n; ++i) {
        std::cout << "  [" << (i + 1) << "]: ";
        int val = 0;
        std::cin >> val;
        clearInput();
        fout.write(reinterpret_cast<const char*>(&val), sizeof(int));
    }

    fout.close();
    std::cout << "File \"" << filename << "\" created and filled successfully.\n";
    return true;
}

bool readBinaryFile(const std::string& filename, std::vector<int>& data) {
    std::ifstream fin(filename, std::ios::binary);
    if (!fin) {
        std::cerr << "Error: could not open file \"" << filename << "\".\n";
        return false;
    }

    int val = 0;
    while (fin.read(reinterpret_cast<char*>(&val), sizeof(int))) {
        data.push_back(val);
    }

    fin.close();
    return true;
}

bool writeBinaryFile(const std::string& filename, const std::vector<int>& data) {
    std::ofstream fout(filename, std::ios::binary);
    if (!fout) {
        std::cerr << "Error: could not create file \"" << filename << "\".\n";
        return false;
    }

    for (int val : data) {
        fout.write(reinterpret_cast<const char*>(&val), sizeof(int));
    }

    fout.close();
    return true;
}

void printBinaryFile(const std::string& filename) {
    std::vector<int> data;
    if (!readBinaryFile(filename, data)) return;

    std::cout << "Contents of \"" << filename << "\": ";
    if (data.empty()) {
        std::cout << "(empty)\n";
    }
    else {
        std::cout << "[ ";
        for (int v : data) std::cout << v << " ";
        std::cout << "]\n";
    }
}

// ─── Main Steps ──────────────────────────────────────────────────────────────

bool prepareInputFile(std::string& filename) {
    std::cout << "Enter the name of input binary file F: ";
    std::getline(std::cin, filename);

    if (fileExists(filename)) {
        if (!handleExistingFile(filename)) return false;
    }

    return fillBinaryFile(filename);
}

bool prepareOutputFile(const std::string& filename) {
    if (fileExists(filename)) {
        if (!handleExistingFile(filename)) return false;
    }
    return true;
}

bool processFiles(const std::string& fnF,
    const std::string& fnF1,
    const std::string& fnF2) {
    std::vector<int> source;
    if (!readBinaryFile(fnF, source)) return false;

    std::cout << "\n--- Input file F ---\n";
    std::cout << "Data: [ ";
    for (int v : source) std::cout << v << " ";
    std::cout << "]\n";

    std::vector<int> multOf5;
    std::vector<int> negMultOf3;

    for (int v : source) {
        if (v % 5 == 0)
            multOf5.push_back(v);
        if (v < 0 && v % 3 == 0)
            negMultOf3.push_back(v);
    }

    if (!writeBinaryFile(fnF1, multOf5)) return false;
    if (!writeBinaryFile(fnF2, negMultOf3)) return false;

    return true;
}

void showResults(const std::string& fnF1, const std::string& fnF2) {
    std::cout << "\n--- Processing Results ---\n\n";

    std::cout << "F1 (numbers divisible by 5):\n";
    printBinaryFile(fnF1);

    std::cout << "\nF2 (negative numbers divisible by 3):\n";
    printBinaryFile(fnF2);
}

// ─── Entry Point ─────────────────────────────────────────────────────────────

int main() {
    const std::string fileF1 = "F1_mult5.bin";
    const std::string fileF2 = "F2_neg_mult3.bin";

    std::cout << "============================================\n";
    std::cout << "  Variant 19: Binary File Processing\n";
    std::cout << "============================================\n\n";

    std::string fileF;
    if (!prepareInputFile(fileF)) return 1;

    std::cout << "\n[Checking output file F1: \"" << fileF1 << "\"]\n";
    if (!prepareOutputFile(fileF1)) return 1;

    std::cout << "\n[Checking output file F2: \"" << fileF2 << "\"]\n";
    if (!prepareOutputFile(fileF2)) return 1;

    if (!processFiles(fileF, fileF1, fileF2)) return 1;

    showResults(fileF1, fileF2);

    std::cout << "\nProgram finished successfully.\n";
    return 0;
}