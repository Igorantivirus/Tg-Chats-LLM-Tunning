#pragma once

#include "TextEntityHandler.hpp"

class IdentityHandler : public TextEntityHandler
{
public:
    std::string handle(const std::string &inner, const nlohmann::json &node) override
    {
        return inner;
    }
};