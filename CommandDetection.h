#ifndef COMMAND_DETECTION_H
#define COMMAND_DETECTION_H

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <regex>
#include "Marksheet.h"

// Remove spaces at the beginning and end.
inline std::string trimText(const std::string& text)
{
    size_t first = text.find_first_not_of(" \t\n\r");

    if (first == std::string::npos)
        return "";

    size_t last = text.find_last_not_of(" \t\n\r");

    return text.substr(first, last - first + 1);
}

// Convert text to uppercase.
inline std::string toUpperText(std::string text)
{
    std::transform(text.begin(), text.end(), text.begin(),
        [](unsigned char c) { return static_cast<char>(std::toupper(c)); });

    return text;
}

// Split comma-separated values while preserving commas inside quotes.
inline std::vector<std::string> splitValues(const std::string& text)
{
    std::vector<std::string> values;
    std::string current;
    bool insideQuotes = false;

    for (char c : text)
    {
        if (c == '"')
            insideQuotes = !insideQuotes;

        if (c == ',' && !insideQuotes)
        {
            values.push_back(trimText(current));
            current.clear();
        }
        else
        {
            current += c;
        }
    }

    if (!current.empty())
        values.push_back(trimText(current));

    return values;
}

// Extract the marksheet name from a CREATE MARKSHEET statement.
inline std::string extractMarksheetName(const std::string& statement)
{
    std::regex pattern(
        R"(CREATE\s+MARKSHEET\s+([A-Za-z0-9_]+)\s*\()",
        std::regex_constants::icase
    );

    std::smatch match;

    if (std::regex_search(statement, match, pattern))
        return match[1].str();

    return "";
}

// Create a marksheet from the lecturer's column-definition format.

inline bool processCreateMarksheet(
    const std::string& statement,
    std::vector<Marksheet>& marksheets,
    std::ostream& outputFile)
{
    std::string name = extractMarksheetName(statement);

    if (name.empty())
    {
        std::cout << "ERROR: Invalid CREATE MARKSHEET statement.\n";
        return false;
    }

    std::vector<std::string> columnNames;
    std::vector<std::string> columnTypes;

    // Detect every column name followed by a colon.
std::regex columnNamePattern(
    R"REGEX("([^"]*)"\s*:)REGEX"
);

    auto begin = std::sregex_iterator(
        statement.begin(), statement.end(), columnNamePattern);

    auto end = std::sregex_iterator();

    for (auto it = begin; it != end; ++it)
    {
        std::string columnName = (*it)[1].str();

        // Check for an empty column name.
if (columnName.empty())
{
    std::cout << "ERROR: Column name cannot be empty.\n";
    std::cout << "Marksheet was not created.\n";
    return false;
}

        // Check for duplicate column names.
for (const std::string& existingName : columnNames)
{
    if (existingName == columnName)
    {
        std::cout << "ERROR: Duplicate column name: "
                  << columnName << ".\n";
        std::cout << "Marksheet was not created.\n";
        return false;
    }
}

        // Find the position immediately after the colon.
        size_t position =
            static_cast<size_t>((*it).position() + (*it).length());

        // Skip spaces.
        while (position < statement.length() &&
               std::isspace(
                   static_cast<unsigned char>(statement[position])))
        {
            position++;
        }

        // Check whether a datatype was provided.
        if (position >= statement.length() ||
            statement[position] != '"')
        {
            std::cout << "ERROR: Missing datatype for column "
                      << columnName << ".\n";
            std::cout << "Marksheet was not created.\n";
            return false;
        }

        // Find the closing quotation mark.
        size_t closingQuote = statement.find('"', position + 1);

        if (closingQuote == std::string::npos)
        {
            std::cout << "ERROR: Incomplete datatype for column "
                      << columnName << ".\n";
            return false;
        }

        std::string columnType =
            statement.substr(position + 1,
                             closingQuote - position - 1);

        if (columnType.empty())
        {
            std::cout << "ERROR: Missing datatype for column "
                      << columnName << ".\n";
            return false;
        }

        if (columnType != "str" && columnType != "int")
        {
            std::cout << "ERROR: Unsupported column type: "
                      << columnType << "\n";
            return false;
        }

        columnNames.push_back(columnName);
        columnTypes.push_back(columnType);
    }

    if (columnNames.empty())
    {
        std::cout << "ERROR: No column definitions found.\n";
        return false;
    }

    if (!createMarksheet(
        marksheets, name, columnNames, columnTypes))
    {
        std::cout << "ERROR: Could not create marksheet '"
                  << name << "'. It may already exist.\n";
        return false;
    }

    // Display the original CREATE MARKSHEET block.
    std::cout << "\n========== CREATE MARKSHEET BLOCK ==========\n";
    std::cout << statement << "\n";
    std::cout << "============================================\n";

    // Save the original CREATE MARKSHEET block.
    outputFile << "\n========== CREATE MARKSHEET BLOCK ==========\n";
    outputFile << statement << "\n";
    outputFile << "============================================\n";

    // Display and save detected column datatypes.
    std::cout << "\nDETECTED COLUMN DATATYPES\n";
    outputFile << "\nDETECTED COLUMN DATATYPES\n";

    for (size_t i = 0; i < columnNames.size(); i++)
    {
        std::string datatype =
            columnNames[i] + " : " + columnTypes[i];

        std::cout << datatype << "\n";
        outputFile << datatype << "\n";
    }

    std::cout << "\nMarksheet '" << name
              << "' created successfully.\n";

    outputFile << "\nMarksheet '" << name
               << "' created successfully.\n";

    return true;
}

// INSERT INTO marksheet LOC number SET [values];
inline void processInsert(
    const std::string& statement,
    std::vector<Marksheet>& marksheets)
{
    std::regex pattern(
        R"(^INSERT\s+INTO\s+([A-Za-z0-9_]+)\s+LOC\s+([0-9]+)\s+SET\s*\[(.*)\]\s*;?$)",
        std::regex_constants::icase
    );

    std::smatch match;

    if (!std::regex_match(statement, match, pattern))
    {
        std::cout << "ERROR: Invalid INSERT statement.\n";
        return;
    }

    std::string name = match[1].str();
    int location = std::stoi(match[2].str());

    Marksheet* marksheet = findMarksheet(marksheets, name);

    if (marksheet == nullptr)
    {
        std::cout << "ERROR: Marksheet '" << name
                  << "' does not exist.\n";
        return;
    }

    std::vector<std::string> values =
        splitValues(match[3].str());

    if (insertStudentRecord(*marksheet, location, values))
    {
        std::cout << "Student record inserted into '"
                  << name << "' at location "
                  << location << ".\n";
    }
    else
    {
        std::cout << "ERROR: Could not insert student record.\n";
    }
}

// PRINT marksheet;
inline void processPrint(
    const std::string& statement,
    std::vector<Marksheet>& marksheets,
    std::ostream& outputFile)
{
    std::regex pattern(
        R"(^PRINT\s+([A-Za-z0-9_]+)\s*;?$)",
        std::regex_constants::icase
    );

    std::smatch match;

    if (!std::regex_match(statement, match, pattern))
    {
        std::cout << "ERROR: Invalid PRINT statement.\n";
        return;
    }

    std::string name = match[1].str();

    Marksheet* marksheet = findMarksheet(marksheets, name);

    if (marksheet == nullptr)
    {
        std::cout << "ERROR: Marksheet '" << name
                  << "' does not exist.\n";
        return;
    }

    // Display CSV format on screen and save CSV format to the output file.
    printMarksheet(*marksheet, std::cout, true);
    printMarksheet(*marksheet, outputFile, false);
}

// Main command dispatcher for the required commands.
inline void runStatement(
    const std::string& originalStatement,
    std::vector<Marksheet>& marksheets,
    std::string& activeMarksheetName,
    std::ostream& outputFile)
{
    std::string statement = trimText(originalStatement);
    if (statement.empty()) return;

    std::string upper = toUpperText(statement);
    static bool expectingMarkbookName = false;

    if (upper.find("CREATE FILE") == 0) return;

    if (upper == "MARKBOOKS;" || upper == "MARKBOOKS")
    {
        expectingMarkbookName = true;
        return;
    }

    if (upper == "MARKSHEETS;")
    {
        expectingMarkbookName = false;
        return;
    }

    if (expectingMarkbookName)
    {
        std::regex markbookPattern(R"(^[A-Za-z0-9_]+\s*;?$)");
        if (std::regex_match(statement, markbookPattern))
        {
            std::string markbookName = statement;
            if (!markbookName.empty() && markbookName.back() == ';')
                markbookName.pop_back();
            markbookName = trimText(markbookName);
            std::cout << "Markbook: " << markbookName << "\n";
            outputFile << "Markbook: " << markbookName << "\n";
            expectingMarkbookName = false;
            return;
        }
    }

    if (upper.find("CREATE MARKSHEET") == 0)
    {
        if (processCreateMarksheet(statement, marksheets, outputFile))
            activeMarksheetName = extractMarksheetName(statement);
        return;
    }
    if (upper.find("INSERT INTO") == 0)
    {
        processInsert(statement, marksheets);
        return;
    }
    if (upper.find("PRINT ") == 0)
    {
        processPrint(statement, marksheets, outputFile);
        return;
    }

    std::cout << "WARNING: Unrecognised statement: " << statement << "\n";
}

#endif
