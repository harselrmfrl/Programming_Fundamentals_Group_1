#ifndef FILE_HANDLING_H
#define FILE_HANDLING_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

// Function 1: Convert the input text to uppercase
inline std::string toUpperCase(std::string text)
{
    std::transform(
        text.begin(),
        text.end(),
        text.begin(),
        [](unsigned char c)
        {
            return static_cast<char>(std::toupper(c));
        }
    );

    return text;
}

// Function 2: Reads all lines from the specified input file
inline bool readInputFile(
    const std::string& filename,
    std::vector<std::string>& inputLines
)
{
    std::ifstream inputFile(filename);

    if (!inputFile.is_open())
    {
        std::cout << "ERROR: Unable to open input file: "
                  << filename << std::endl;
        return false;
    }

    std::string line;

    while (std::getline(inputFile, line))
    {
        inputLines.push_back(line);
    }

    inputFile.close();

    std::cout << "Input file loaded successfully."
              << std::endl;

    return true;
}

// Function 3: Display input file contents
inline void displayInputFile(
    const std::vector<std::string>& inputLines
)
{
    std::cout << "\n========== INPUT FILE CONTENTS ==========\n";

    for (const std::string& line : inputLines)
    {
        std::cout << line << std::endl;
    }

    std::cout << "=========================================\n";
}

// Function 4: Save the original input file contents to a text file.
inline bool saveInputFileContents(
    const std::vector<std::string>& inputLines,
    const std::string& filename
)
{
    std::ofstream inputCopy(filename);

    if (!inputCopy.is_open())
    {
        std::cout << "ERROR: Unable to save input contents to: "
                  << filename << std::endl;
        return false;
    }

    for (const std::string& line : inputLines)
    {
        inputCopy << line << std::endl;
    }

    inputCopy.close();
    return true;
}

// Function 5: Extract output filename
inline std::string extractOutputFilename(
    const std::vector<std::string>& inputLines
)
{
    for (const std::string& line : inputLines)
    {
        std::string upperLine = toUpperCase(line);

        std::size_t position = upperLine.find("CREATE FILE");

        if (position != std::string::npos)
        {
            std::string command = line.substr(position + 11);

            std::size_t start =
                command.find_first_not_of(" \t");

            if (start == std::string::npos)
            {
                return "";
            }

            command = command.substr(start);

            std::size_t end =
                command.find_last_not_of(" \t\r;");

            if (end == std::string::npos)
            {
                return "";
            }

            command = command.substr(0, end + 1);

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

// Function 6: Create output file
inline bool createOutputFile(
    const std::string& filename,
    std::ofstream& outputFile
)
{
    outputFile.open(filename);

    if (!outputFile.is_open())
    {
        std::cout << "ERROR: Unable to create output file: "
                  << filename << std::endl;
        return false;
    }

    std::cout << "Output file created successfully: "
              << filename << std::endl;

    return true;
}

// Function 7: Write output line
inline void writeOutputLine(
    std::ofstream& outputFile,
    const std::string& line
)
{
    if (outputFile.is_open())
    {
        outputFile << line << std::endl;
    }
}

#endif