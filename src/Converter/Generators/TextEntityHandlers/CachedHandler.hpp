#pragma once

#include <memory>
#include <string>
#include <unordered_map>

#include "TextEntityHandler.hpp"

class CachedHandler : public TextEntityHandler
{
public:
    CachedHandler(std::unique_ptr<TextEntityHandler> gen)
        : gen_(std::move(gen))
    {
    }

    std::string handle(const std::string &inner, const nlohmann::json &node) override
    {
        auto [it, inserted] = saved_.try_emplace(inner);
        if (inserted)
            it->second = gen_->handle(inner, node);
        return it->second;
    }

private:
    std::unique_ptr<TextEntityHandler> gen_;
    std::unordered_map<std::string, std::string> saved_;
};