#pragma once

#include <cstdint>

enum class ChatRole : std::uint8_t
{
    None,
    Person,
    Interlocutor
};