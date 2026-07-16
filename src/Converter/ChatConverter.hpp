#pragma once

#include <iostream>
#include <nlohmann/json.hpp>
#include <optional>

#include "ConverterException.hpp"
#include "TextConverter.hpp"
#include "Types/Dialog.hpp"

class ChatConverter
{
public:
    ChatConverter(const HandlersFactory &factory)
        : converter_(factory)
    {
    }

    // @return {диалог; имя собеседника}
    std::pair<std::vector<Dialog>, std::string> cutUp(const nlohmann::json &chat, const std::time_t timeGapForCut, const std::string &mainUserFromId)
    {
        if (!chat.is_object())
            return {};
        if (getString(chat, "type") != "personal_chat")
            return {};

        std::string name = getString(chat, "name");
        std::vector<Dialog> dialogs = cutDialogs(chat.value("messages", nlohmann::json::array()), timeGapForCut, mainUserFromId);

        return std::make_pair(std::move(dialogs), std::move(name));
    }

    const std::size_t getCountOfUnreadableMessages() const
    {
        return unreadable_;
    }

    std::set<std::string> getUnknowntypes() const
    {
        return converter_.unknownTypes();
    }

private:
    TextConverter converter_;

    std::size_t unreadable_ = 0;

private:
    struct RawMessage
    {
        std::string message;
        std::string fromId;
        std::time_t unixTime;
    };

    static std::string getString(const nlohmann::json &j, const char *key)
    {
        const auto it = j.find(key);
        return (it != j.end() && it->is_string()) ? it->get<std::string>() : std::string{};
    }
    static std::time_t toTime(const std::string &str, const std::time_t defVal = 0)
    {
        try
        {
            return std::stoll(str);
        }
        catch (...)
        {
            return defVal;
        }
    }

private:
    std::optional<RawMessage> tryParseMessage(const nlohmann::json &node)
    {
        if (getString(node, "type") != "message")
            return std::nullopt;
        RawMessage msg;
        try
        {
            msg.message = converter_.toOneMessage(node.value("text", nlohmann::json("")));
        }
        catch (const ConverterException &ex)
        {
            std::cerr << "Error: " << ex.what() << '\n';
            ++unreadable_;
        }
        if (msg.message.empty())
            return std::nullopt;
        msg.unixTime = toTime(getString(node, "date_unixtime"), 0);
        if (msg.unixTime == 0)
            return std::nullopt;
        msg.fromId = getString(node, "from_id");
        if (msg.fromId.empty())
            return std::nullopt;
        return msg;
    }

    std::vector<Dialog> cutDialogs(const nlohmann::json &messages, const std::time_t timeGapForCut, const std::string &mainUserFromId)
    {
        std::vector<Dialog> res;
        for (auto it = messages.begin(); it != messages.end();)
        {
            Dialog dialog = cutDialog(messages, it, timeGapForCut, mainUserFromId);
            if (!dialog.messages.empty() && dialog.firstMessageAuthorRole != ChatRole::None)
                res.push_back(std::move(dialog));
        }
        return res;
    }

    Dialog cutDialog(const nlohmann::json &messages, nlohmann::json::const_iterator &it, const std::time_t timeGapForCut, const std::string &mainUserFromId)
    {
        Dialog dialog;
        std::string message;
        std::time_t lastUnixtime = 0;
        std::string lastFromId;

        for (; it != messages.end(); ++it)
        {
            std::optional<RawMessage> msg = tryParseMessage(*it);
            if (!msg)
                continue;

            if (dialog.firstMessageAuthorRole == ChatRole::None)
                dialog.firstMessageAuthorRole = msg->fromId == mainUserFromId ? ChatRole::Person : ChatRole::Interlocutor;

            if (lastUnixtime != 0 && lastUnixtime + timeGapForCut < msg->unixTime)
                break;

            if (!lastFromId.empty() && lastFromId != msg->fromId) // смена говорящего: флаш, НЕ сброс
            {
                dialog.messages.push_back(std::move(message));
                message.clear();
            }

            if (!message.empty())
                message += '\n';                // склейка очереди — разделитель, который мы обсуждали
            message += std::move(msg->message); // <-- накопление, которого не было

            lastFromId = std::move(msg->fromId); // состояние обновляется ВСЕГДА, безусловно
            lastUnixtime = msg->unixTime;
        }

        if (!message.empty())
            dialog.messages.push_back(std::move(message));
        return dialog;
    }
};
