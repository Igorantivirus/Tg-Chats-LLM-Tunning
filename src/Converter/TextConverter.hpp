#pragma once

#include <set>
#include <string>

#include <nlohmann/json.hpp>

#include "ConverterException.hpp"
#include "Generators/HandlersFactory.hpp"

class TextConverter
{
public:
    TextConverter(const HandlersFactory &factory)
    {
        handlers_ = factory.getHandlers();
    }

    std::string toOneMessage(const nlohmann::json &text)
    {
        return flatten(text);
    }

    const std::set<std::string> &unknownTypes() const
    {
        return unknownTypes_;
    }

    void clearUnknownTypes()
    {
        unknownTypes_.clear();
    }

private:
    std::set<std::string> unknownTypes_;

    std::unordered_map<std::string, std::unique_ptr<TextEntityHandler>> handlers_;

private:
    std::string flatten(const nlohmann::json &node)
    {
        if (node.is_string())
            return node.get<std::string>();

        if (node.is_array())
        {
            std::string res;
            for (const auto &part : node)
                res += flatten(part);
            return res;
        }

        if (!node.is_object() || !node.contains("type"))
            throw ConverterException(std::string("Malformed text elem: ") + node.dump());

        const std::string type = node["type"].get<std::string>();
        const std::string inner = flatten(node.value("text", nlohmann::json(""))); // рекурсия решает вложенность

        if (auto found = handlers_.find(type); found != handlers_.end())
            return found->second->handle(inner, node);

        unknownTypes_.insert(type); // не падаем — деградируем и запоминаем
        return inner;
    }
};