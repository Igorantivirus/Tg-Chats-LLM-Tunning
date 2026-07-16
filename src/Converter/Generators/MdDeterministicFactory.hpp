#pragma once

#include <memory>

#include "HandlersFactory.hpp"
#include "TextEntityHandlers/IdentityHandler.hpp"
#include "TextEntityHandlers/Personalentityhandlers.hpp"
#include "TextEntityHandlers/WrappedHandler.hpp"
#include "TextEntityHandlers/CachedHandler.hpp"

class MdDeterministicFactory : public HandlersFactory
{
public:
    std::unordered_map<std::string, std::unique_ptr<TextEntityHandler>> getHandlers() const override
    {
        std::unordered_map<std::string, std::unique_ptr<TextEntityHandler>> res;

        res.emplace("plain",         std::make_unique<IdentityHandler>());
        res.emplace("underline",     std::make_unique<IdentityHandler>());
        
        res.emplace("bold",          std::make_unique<WrappedHandler>("**", "**"));
        res.emplace("italic",        std::make_unique<WrappedHandler>("*", "*"));
        res.emplace("strikethrough", std::make_unique<WrappedHandler>("~~", "~~"));
        res.emplace("spoiler",       std::make_unique<WrappedHandler>("||", "||"));
        res.emplace("code",          std::make_unique<WrappedHandler>("`", "`"));
        
        res.emplace("pre",           std::make_unique<PreHandler>());
        res.emplace("blockquote",    std::make_unique<BlockquoteHandler>());
        
        res.emplace("text_link",     std::make_unique<CachedHandler>(std::make_unique<TextLinkHandler>()));
        res.emplace("link",          std::make_unique<CachedHandler>(std::make_unique<LinkHandler>()));
        res.emplace("phone",         std::make_unique<CachedHandler>(std::make_unique<PhoneHandler>()));
        res.emplace("email",         std::make_unique<CachedHandler>(std::make_unique<EmailHandler>()));
        res.emplace("bank_card",     std::make_unique<CachedHandler>(std::make_unique<CardHandler>()));
        res.emplace("mention",       std::make_unique<CachedHandler>(std::make_unique<MentionHandler>()));

        return res;
    }
};