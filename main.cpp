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
#include <exception>

#include "FileHandling.h"
#include "CommandDetection.h"

int main(int argc, char* argv[])
{
    std::vector<std::string> inputLines;
    std::string inputFilename;

    // Check whether an input filename was provided.
    if (argc < 2)
    {
        std::cout << "Usage: ./main <input_filename.ms>\n";
        return 1;
    }

    inputFilename = argv[1];

    // Read the input file.
    if (!readInputFile(inputFilename, inputLines))
    {
        std::cout << "ERROR: Unable to read input file: "
                  << inputFilename << "\n";
        return 1;
    }

    std::cout << "====================================\n";
    std::cout << "       STUDENT MARKSHEET SYSTEM\n";
    std::cout << "====================================\n\n";

    std::cout << "Input file: " << inputFilename << "\n\n";

    // Display the original input file.
    std::cout << "========== INPUT FILE ==============\n";
    displayInputFile(inputLines);
    std::cout << "====================================\n\n";

    // Extract the output filename from CREATE FILE.
std::string outputFilename =
    extractOutputFilename(inputLines);

if (outputFilename.empty())
{
    std::cout << "ERROR: CREATE FILE statement not found.\n";
    return 1;
}

outputFilename = "output/" + outputFilename;

    // Save the complete original input contents separately.
    const std::string inputContentsFilename = "output/inputContents.txt";

    if (!saveInputFileContents(inputLines, inputContentsFilename))
    {
        return 1;
    }

    std::cout << "Original input contents saved to: "
              << inputContentsFilename << "\n\n";

    // Create the processed output file.
    std::ofstream outputFile;

    if (!createOutputFile(outputFilename, outputFile))
    {
        std::cout << "ERROR: Unable to create output file: "
                  << outputFilename << "\n";
        return 1;
    }

    std::cout << "Output file: "
              << outputFilename << "\n\n";

    // Store all marksheets.
    std::vector<Marksheet> marksheets;

    std::string activeMarksheetName;

    // Collect complete statements from the input file.
    std::string statement;

    for (const std::string& line : inputLines)
    {
        std::string cleanedLine = trimText(line);

        // Skip empty lines if no statement is being collected.
        if (cleanedLine.empty() && statement.empty())
            continue;

        // Preserve line breaks inside multiline statements.
        if (!statement.empty())
            statement += "\n";

        statement += cleanedLine;

// Process MARKBOOKS as a separate command.
if (toUpperText(cleanedLine) == "MARKBOOKS" ||
    toUpperText(cleanedLine) == "MARKBOOKS;")
{
    try
    {
        runStatement(
            statement,
            marksheets,
            activeMarksheetName,
            outputFile
        );
    }
    catch (const std::exception& error)
    {
        std::cout << "ERROR: "
                  << error.what() << "\n";
    }

    statement.clear();
}
else if (cleanedLine.find(';') != std::string::npos)
{
    try
    {
        runStatement(
            statement,
            marksheets,
            activeMarksheetName,
            outputFile
        );
    }
    catch (const std::exception& error)
    {
        std::cout << "ERROR: "
                  << error.what() << "\n";
    }

    statement.clear();
}
}


    // Process any remaining statement.
    if (!statement.empty())
    {
        try
        {
            runStatement(
                statement,
                marksheets,
                activeMarksheetName,
                outputFile
            );
        }
        catch (const std::exception& error)
        {
            std::cout << "ERROR: "
                      << error.what() << "\n";
        }
    }

    // Close the output file.
    outputFile.close();

    std::cout << "\n====================================\n";
    std::cout << "       PROGRAM COMPLETED\n";
    std::cout << "====================================\n";

    std::cout << "Processed output saved to: "
              << outputFilename << "\n";
    std::cout << "Original input saved to: "
              << inputContentsFilename << "\n";

    return 0;
}
