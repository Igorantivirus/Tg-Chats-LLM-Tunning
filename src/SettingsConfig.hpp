#pragma once

#include <string>
#include <ctime>

struct SettingsConfig
{
    std::string systemPromt;
    std::string inputFile;
    std::string outputFile;
    std::string mainUserFromId;
    std::time_t timeGapToCutDialog;
};