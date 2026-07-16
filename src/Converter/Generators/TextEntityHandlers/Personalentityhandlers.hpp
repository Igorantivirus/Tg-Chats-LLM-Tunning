#pragma once

#include <algorithm>
#include <cctype>
#include <string>

#include <Utils/Random.hpp>
#include <nlohmann/json.hpp>

#include "TextEntityHandler.hpp"

class LinkHandler : public TextEntityHandler
{
public:
    LinkHandler()
        : strRnd_(utils::StringSettings::allow(false, true, true)) // a-z, 0-9
    {
    }

    std::string handle(const std::string &origin, const nlohmann::json &) override
    {
        const std::size_t schemeEnd = origin.find("://");
        const std::size_t domainStart = (schemeEnd == std::string::npos) ? 0 : schemeEnd + 3;

        const std::size_t pathStart = origin.find('/', domainStart);
        if (pathStart == std::string::npos)
            return origin; // голый домен — маскировать нечего

        const std::string head = origin.substr(0, pathStart);
        const std::size_t tailLen = origin.size() - pathStart - 1;

        // длину примерно сохраняем, но в разумных пределах
        const std::size_t fakeLen = std::clamp<std::size_t>(tailLen, 4, 24);
        return head + '/' + strRnd_.generate(fakeLen);
    }

private:
    utils::RandomString strRnd_;
};

class EmailHandler : public TextEntityHandler
{
public:
    EmailHandler()
        : strRnd_(utils::StringSettings::allow(false, true, true)) // a-z, 0-9
    {
    }

    std::string handle(const std::string &origin, const nlohmann::json &) override
    {
        const std::size_t at = origin.find('@');
        const std::size_t localLen = (at == std::string::npos) ? origin.size() : at;

        const std::size_t fakeLen = std::clamp<std::size_t>(localLen, 3, 16);
        return strRnd_.generate(fakeLen) + "@example.com";
    }

private:
    utils::RandomString strRnd_;
};

class CardHandler : public TextEntityHandler
{
public:
    CardHandler()
        : digitRnd_(utils::StringSettings::allow(false, false, true)) // 0-9
    {
    }

    std::string handle(const std::string &origin, const nlohmann::json &) override
    {
        std::string res = origin;
        for (auto &c : res)
            if (std::isdigit(static_cast<unsigned char>(c)))
                c = digitRnd_.generateChar();
        return res;
    }

private:
    utils::RandomString digitRnd_;
};

class MentionHandler : public TextEntityHandler
{
public:
    MentionHandler()
        : strRnd_(utils::StringSettings::allow(false, true, true, "_"))
    {
    }

    std::string handle(const std::string &origin, const nlohmann::json &) override
    {
        std::string res;
        std::size_t len = origin.size();

        if (!origin.empty() && origin[0] == '@')
        {
            res += '@';
            --len;
        }

        res += strRnd_.generate(std::clamp<std::size_t>(len, 5, 20));
        return res;
    }

private:
    utils::RandomString strRnd_;
};

class TextLinkHandler : public TextEntityHandler
{
public:
    std::string handle(const std::string &inner, const nlohmann::json &node) override
    {
        if (looksLikeUrl(inner))
            return linkHandler_.handle(inner, node);
        return inner;
    }

private:
    static bool looksLikeUrl(const std::string &s)
    {
        return s.rfind("http://", 0) == 0 ||
               s.rfind("https://", 0) == 0 ||
               s.rfind("www.", 0) == 0 ||
               s.rfind("t.me/", 0) == 0;
    }

    LinkHandler linkHandler_;
};

class PhoneHandler : public TextEntityHandler
{
public:
    PhoneHandler()
    {
        utils::StringSettings setts = utils::StringSettings::allow(false, false, true);
        strRnd_.setSettings(std::move(setts));
    }

    std::string handle(const std::string &origin, const nlohmann::json &node) override
    {
        std::string res = origin;
        for (auto &c : res)
            if (std::isdigit(c))
                c = strRnd_.generateChar();
        return res;
    }

private:
    utils::RandomString strRnd_;
};

class PreHandler : public TextEntityHandler
{
public:
    std::string handle(const std::string &origin, const nlohmann::json &node) override
    {
        return "```" + node.value("language", "") + '\n' + origin + "\n```";
    }
};

class BlockquoteHandler : public TextEntityHandler
{
public:
    std::string handle(const std::string &origin, const nlohmann::json &node) override
    {
        return prefixLines(origin, "> ");
    }

private:
    static std::string prefixLines(const std::string &s, std::string_view prefix)
    {
        std::string res;
        size_t start = 0;
        while (start <= s.size())
        {
            size_t end = s.find('\n', start);
            res += prefix;
            res += s.substr(start, end == std::string::npos ? std::string::npos : end - start);
            if (end == std::string::npos)
                break;
            res += '\n';
            start = end + 1;
        }
        return res;
    }
};