#pragma once

#include <memory>
#include <string>
#include <unordered_map>

#include "TextEntityHandlers/TextEntityHandler.hpp"

class HandlersFactory
{
public:
    virtual ~HandlersFactory() = default;

    virtual std::unordered_map<std::string, std::unique_ptr<TextEntityHandler>> getHandlers() const = 0;
};