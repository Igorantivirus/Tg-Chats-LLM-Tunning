#pragma once

#include "ChatConverter.hpp"
#include "Types/Dialog.hpp"
#include <nlohmann/json.hpp>

class JsonConverter
{
public:
    struct Settings
    {
        std::string systemPromt;
        std::string mainUserFromId;
        std::time_t timeGapForCut;
    };

    struct Bagreport
    {
        Bagreport(const std::set<std::string> &unknownTypes, const std::size_t unreadable)
            : unknownTypes(unknownTypes),
              unreadable(unreadable)
        {
        }

        const std::set<std::string> &unknownTypes;
        const std::size_t unreadable;
    };

public:
    JsonConverter(const HandlersFactory &factory)
        : converter_(factory)
    {
    }

    std::vector<nlohmann::json> convert(const nlohmann::json &json, const Settings &setts)
    {
        const auto chatsIt = json.find("chats");
        if (chatsIt == json.end() || !chatsIt->is_object())
            return {};
        const auto listIt = chatsIt->find("list");
        if (listIt == chatsIt->end() || !listIt->is_array())
            return {};

        std::vector<Dialog> correctDialogs;
        for (const nlohmann::json &chat : *listIt)
        {
            auto [dialogs, name] = converter_.cutUp(chat, setts.timeGapForCut, setts.mainUserFromId);
            for (auto &&dialog : dialogs)
                if (isCorrectDialog(dialog))
                    correctDialogs.push_back(std::move(dialog));
        }

        return convert(correctDialogs, setts);
    }

    Bagreport getBagReport() const
    {
        return Bagreport(converter_.getUnknowntypes(), converter_.getCountOfUnreadableMessages());
    }

private:
    ChatConverter converter_;

private:
    bool isCorrectDialog(const Dialog &dialog)
    {
        if (dialog.messages.size() % 2 != 0)
            return false;
        if (dialog.firstMessageAuthorRole != ChatRole::Interlocutor)
            return false;
        return true;
    }

    std::vector<nlohmann::json> convert(const std::vector<Dialog> &dialogs, const Settings &setts)
    {
        std::vector<nlohmann::json> res;

        for (const Dialog &dialog : dialogs)
            res.push_back(toJson(dialog, setts));

        return res;
    }

    nlohmann::json toJson(const Dialog &dialog, const Settings &setts)
    {
        nlohmann::json::array_t messages;
        messages.push_back(getStructure("system", setts.systemPromt));

        std::string roles[] = {"user", "assistant"};
        bool ind = false;
        for (const std::string &msg : dialog.messages)
        {
            messages.push_back(getStructure(roles[ind], msg));
            ind = !ind;
        }
        nlohmann::json json;
        json["messages"] = std::move(messages);
        return json;
    }

    nlohmann::json getStructure(std::string role, std::string content)
    {
        nlohmann::json res;
        res["role"] = std::move(role);
        res["content"] = std::move(content);
        return res;
    }
};