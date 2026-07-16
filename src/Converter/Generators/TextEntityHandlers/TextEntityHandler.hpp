#pragma once

#include <string>

#include <nlohmann/json.hpp>

class TextEntityHandler
{
public:
    virtual ~TextEntityHandler() = default;
    virtual std::string handle(const std::string &inner, const nlohmann::json &node) = 0;
};