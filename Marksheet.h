#ifndef MARKSHEET_H
#define MARKSHEET_H

#include <iostream>
#include <string>
#include <vector>
#include "MarksheetStructure.h"
#include "DataTypes.h"

// Find an existing marksheet by name.
inline Marksheet* findMarksheet(
    std::vector<Marksheet>& marksheets, const std::string& name)
{
    for (Marksheet& marksheet : marksheets)
        if (marksheet.name == name) return &marksheet;
    return nullptr;
}

// Create a marksheet with its column names and data types.
inline bool createMarksheet(
    std::vector<Marksheet>& marksheets,
    const std::string& name,
    const std::vector<std::string>& columnNames,
    const std::vector<std::string>& columnTypes)
{
    if (findMarksheet(marksheets, name) != nullptr)
    {
    std::cout << "ERROR: Marksheet already exists.\n";
    return false;
    }

    if (columnNames.empty() || columnNames.size() != columnTypes.size())
    {
        std::cout << "ERROR: Invalid marksheet column information.\n";
        return false;
    }

    if (columnNames.size() > 10)
    {
        std::cout << "ERROR: A marksheet cannot have more than 10 columns.\n";
        return false;
    }

    Marksheet newMarksheet;
    newMarksheet.name = name;
    newMarksheet.columnNames = columnNames;
    newMarksheet.columnTypes = columnTypes;
    marksheets.push_back(newMarksheet);
    return true;
}

// Insert a student record at the specified one-based location.
inline bool insertStudentRecord(
    Marksheet& marksheet, int location,
    const std::vector<std::string>& values)
{
    if (!validateRow(marksheet, values))
    {
        std::cout << "Student record was not inserted.\n";
        return false;
    }

    if (location < 1 ||
        location > static_cast<int>(marksheet.studentRecords.size()) + 1)
    {
        std::cout << "ERROR: Invalid insertion location.\n";
        return false;
    }

    marksheet.studentRecords.insert(
        marksheet.studentRecords.begin() + (location - 1), values);
    std::cout << "Student record inserted successfully.\n";
    return true;
}

#endif
