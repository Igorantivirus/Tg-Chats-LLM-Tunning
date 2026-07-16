#pragma once

#include "TextEntityHandler.hpp"

class WrappedHandler : public TextEntityHandler
{
public:
    WrappedHandler(std::string prefix, std::string postfix)
        : prefix_(prefix),
          postfix_(postfix)
    {
    }

    std::string handle(const std::string &inner, const nlohmann::json &node) override
    {
        return prefix_ + inner + postfix_;
    }

private:
    std::string prefix_;
    std::string postfix_;
};