#include <fstream>
#include <iostream>

#include "Converter/Generators/MdDeterministicFactory.hpp"
#include "Converter/JsonConverter.hpp"
#include "SettingsConfig.hpp"

#include <nlohmann/json.hpp>

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SettingsConfig, inputFile, outputFile, mainUserFromId, timeGapToCutDialog)

nlohmann::json readJson(const std::string &fName)
{
    std::ifstream in(fName);
    nlohmann::json json;
    in >> json;
    return json;
}

template <typename Config>
Config readConfig(const std::string &fName)
{
    return readJson(fName).get<Config>();
}

int main(int argc, char **argv)
{
#ifdef _WIN32
    std::system("chcp 65001 > nul");
#endif
    if (argc != 2)
    {
        std::cout << "You need set json config for app.";
        return 1;
    }
    SettingsConfig settings = readConfig<SettingsConfig>(argv[1]);

    MdDeterministicFactory factory;

    JsonConverter converter(factory);

    JsonConverter::Settings prSets;
    prSets.systemPromt = settings.systemPromt;
    prSets.mainUserFromId = settings.mainUserFromId;
    prSets.timeGapForCut = settings.timeGapToCutDialog;

    std::vector<nlohmann::json> res = converter.convert(readJson(settings.inputFile), std::move(prSets));

    std::ofstream out(settings.outputFile);
    for (const auto json : res)
        out << json.dump() << '\n';

    return 0;
}