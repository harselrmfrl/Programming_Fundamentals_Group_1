#ifndef MARKSHEET_STRUCTURE_H
#define MARKSHEET_STRUCTURE_H

#include <string>
#include <vector>

struct Marksheet
{
    std::string name;
    std::vector<std::string> columnNames;
    std::vector<std::string> columnTypes;
    std::vector<std::vector<std::string>> studentRecords;
};

#endif
