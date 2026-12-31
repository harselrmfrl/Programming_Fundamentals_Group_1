#ifndef DATA_TYPES_H
#define DATA_TYPES_H

#include <cctype>
#include <iostream>
#include <string>
#include <vector>
#include "MarksheetStructure.h"

// Function 1: Check integer
inline bool isInteger(std::string value)
{
    if (value.empty())
    {
        return false;
    }

    int start = 0;

    // Allow negative integers
    if (value[0] == '-')
    {
        start = 1;
    }

    // Reject a value containing only "-"
    if (start == static_cast<int>(value.length()))
    {
        return false;
    }

    // Check every character
    for (int i = start; i < static_cast<int>(value.length()); i++)
    {
        if (!std::isdigit(static_cast<unsigned char>(value[i])))
        {
            return false;
        }
    }

    return true;
}

// Function 2: Check quoted string
inline bool isQuoted(std::string value)
{
    if (value.length() < 2)
    {
        return false;
    }

    return value.front() == '"' && value.back() == '"';
}

// Function 3: Validate data type
inline bool validateDataType(std::string value, std::string type)
{
    if (type == "str")
    {
        return isQuoted(value);
    }
    else if (type == "int")
    {
        return isInteger(value);
    }

    return false;
}

// Function 4: Validate student row
inline bool validateRow(
    const Marksheet& marksheet,
    const std::vector<std::string>& row
)
{
    if (row.size() != marksheet.columnTypes.size())
    {
        std::cout << "ERROR: Incorrect number of values."
                  << std::endl;
        return false;
    }

    for (int i = 0; i < static_cast<int>(row.size()); i++)
    {
        if (!validateDataType(row[i], marksheet.columnTypes[i]))
        {
            std::cout << "ERROR: Invalid data type at column "
                      << marksheet.columnNames[i] << "."
                      << std::endl;
            return false;
        }
    }

    return true;
}

// Function 5: Remove string quotation marks
inline std::string removeQuotes(std::string value)
{
    if (isQuoted(value))
    {
        return value.substr(1, value.length() - 2);
    }

    return value;
}

// Function 6: Format CSV value
inline std::string formatCSV(std::string value)
{
    value = removeQuotes(value);

    if (value.find(',') != std::string::npos ||
        value.find('"') != std::string::npos ||
        value.find('\n') != std::string::npos)
    {
        std::string formatted = "\"";

        for (char c : value)
        {
            if (c == '"')
            {
                formatted += "\"\"";
            }
            else
            {
                formatted += c;
            }
        }

        formatted += "\"";
        return formatted;
    }

    return value;
}

// Function 7: Print marksheet in CSV format
inline void printMarksheet(
    const Marksheet& marksheet,
    std::ostream& output,
    bool screenOutput
)
{
    if (marksheet.name.empty())
    {
        output << "ERROR: No marksheet available."
               << std::endl;
        return;
    }

    if (marksheet.columnNames.empty())
    {
        output << "ERROR: No columns available."
               << std::endl;
        return;
    }

    // Display column letters on screen only
    if (screenOutput)
    {
        output << "-";

        for (int i = 0;
             i < static_cast<int>(marksheet.columnNames.size()); i++)
        {
            output << "," << char('A' + i);
        }

        output << std::endl;
    }

    // Display column names
    if (screenOutput)
    {
        output << "0,";
    }

    for (int i = 0;
         i < static_cast<int>(marksheet.columnNames.size()); i++)
    {
        output << marksheet.columnNames[i];

        if (i < static_cast<int>(marksheet.columnNames.size()) - 1)
        {
            output << ",";
        }
    }

    output << std::endl;

    // Display student records
    for (int i = 0;
         i < static_cast<int>(marksheet.studentRecords.size()); i++)
    {
        if (screenOutput)
        {
            output << i + 1 << ",";
        }

        for (int j = 0;
             j < static_cast<int>(marksheet.studentRecords[i].size()); j++)
        {
            output << formatCSV(marksheet.studentRecords[i][j]);

            if (j < static_cast<int>(marksheet.studentRecords[i].size()) - 1)
            {
                output << ",";
            }
        }

        output << std::endl;
    }
}

#endif
