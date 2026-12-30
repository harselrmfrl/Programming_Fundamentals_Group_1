// *********************************************************
// Program: main.cpp
// Course: CCP6114 Programming Fundamentals
// Lecture Class: TC4L
// Tutorial Class: TT14L
// Trimester: 2630
//
// Member_1: 263UC265XM | SUTA AQLI BUKHARI TARIBI | sutaaqli4@gmail.com | 6282364216621
// Member_2: 251UC250MG | MUHAMMAD AKMAL MUKHRIZ BIN SHARUL RHMDAN | MUHAMMAD.AKMAL.MUKHRIZ@student.mmu.edu.my | 01110962611
// Member_3: 262UC2547G | QHEZRUL ZINEDINE BIN MOHD KHAIRULFAHMI | QHEZRUL.ZINEDINE.MOHD1@student.mmu.edu.my | 0199801309
// Member_4: 263UC265ZZ | HARSEL RAMA FARREL | HARSEL.RAMA.FARREL@student.mmu.edu.my | 01125706514
//
// *********************************************************
// Task Distribution
// Member_1: File Handling
// Member_2: Command Interpreter
// Member_3: Marksheet Management
// Member_4: Data Types and CSV
// *********************************************************


#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cctype>

using namespace std;

// ---------------------------------------------------------
// Function 1: Convert text to uppercase
// ---------------------------------------------------------
string toUpperCase(string text)
{
    transform(text.begin(), text.end(), text.begin(),
        [](unsigned char c)
        {
            return static_cast<char>(toupper(c));
        });

    return text;
}

// ---------------------------------------------------------
// Function 2: Read input file
// ---------------------------------------------------------
bool readInputFile(const string& filename, vector<string>& inputLines)
{
    ifstream inputFile(filename);

    if (!inputFile.is_open())
    {
        cout << "ERROR: Unable to open input file: "
             << filename << endl;
        return false;
    }

    string line;

    while (getline(inputFile, line))
    {
        inputLines.push_back(line);
    }

    inputFile.close();

    cout << "Input file loaded successfully." << endl;

    return true;
}

// ---------------------------------------------------------
// Function 3: Display input file contents
// ---------------------------------------------------------
void displayInputFile(const vector<string>& inputLines)
{
    cout << "\n========== INPUT FILE CONTENTS ==========\n";

    for (const string& line : inputLines)
    {
        cout << line << endl;
    }

    cout << "=========================================\n";
}

// ---------------------------------------------------------
// Function 4: Extract output filename from CREATE FILE
// ---------------------------------------------------------
string extractOutputFilename(const vector<string>& inputLines)
{
    for (const string& line : inputLines)
    {
        string upperLine = toUpperCase(line);

        size_t position = upperLine.find("CREATE FILE");

        if (position != string::npos)
        {
            string command = line.substr(position + 11);

            // Remove leading and trailing spaces
            size_t start = command.find_first_not_of(" \t");

            if (start == string::npos)
                return "";

            command = command.substr(start);

            size_t end = command.find_last_not_of(" \t\r;");

            if (end == string::npos)
                return "";

            command = command.substr(0, end + 1);

            // Remove quotation marks if present
            if (command.size() >= 2 &&
                command.front() == '"' &&
                command.back() == '"')
            {
                command = command.substr(1, command.size() - 2);
            }

            return command;
        }
    }

    return "";
}

// ---------------------------------------------------------
// Function 5: Create output file
// ---------------------------------------------------------
bool createOutputFile(const string& filename, ofstream& outputFile)
{
    outputFile.open(filename);

    if (!outputFile.is_open())
    {
        cout << "ERROR: Unable to create output file: "
             << filename << endl;
        return false;
    }

    cout << "Output file created successfully: "
         << filename << endl;

    return true;
}

// ---------------------------------------------------------
// Function 6: Write output into file
// ---------------------------------------------------------
void writeOutputLine(ofstream& outputFile, const string& line)
{
    if (outputFile.is_open())
    {
        outputFile << line << endl;
    }
}

// ---------------------------------------------------------
// MAIN PROGRAM
// ---------------------------------------------------------
int main()
{
    vector<string> inputLines;
    string inputFilename;
    string outputFilename;

    cout << "====================================\n";
    cout << "       MARKSPHERE FILE MANAGER\n";
    cout << "====================================\n";

    // Step 1: Get input filename
    cout << "\nEnter input .ms filename: ";
    getline(cin, inputFilename);

    // Step 2: Read input file
    if (!readInputFile(inputFilename, inputLines))
    {
        return 1;
    }

    // Step 3: Display input file
    displayInputFile(inputLines);

    // Step 4: Extract output filename
    outputFilename = extractOutputFilename(inputLines);

    if (outputFilename.empty())
    {
        cout << "\nERROR: CREATE FILE command not found "
             << "or output filename is missing.\n";

        return 1;
    }

    cout << "\nOutput filename detected: "
         << outputFilename << endl;

    // Step 5: Create output file
    ofstream outputFile;

    if (!createOutputFile(outputFilename, outputFile))
    {
        return 1;
    }

    // Step 6: Demonstrate writing output
    writeOutputLine(outputFile, "MARKSPHERE OUTPUT");
    writeOutputLine(outputFile, "Output file created successfully.");

    outputFile.close();

    cout << "\nOutput file saved successfully.\n";

    cout << "\n====================================\n";
    cout << "          PROGRAM FINISHED\n";
    cout << "====================================\n";

    return 0;
}

// g++ main.cpp -o main
// ./main