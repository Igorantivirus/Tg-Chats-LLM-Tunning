#pragma once

#include <string>
#include <vector>

#include "ChatRole.hpp"

struct Dialog
{
    ChatRole firstMessageAuthorRole = ChatRole::None;
    std::vector<std::string> messages;
};