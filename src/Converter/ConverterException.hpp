#pragma once

#include <exception>
#include <string>

class ConverterException : public std::exception
{
public:
    ConverterException(std::string str) noexcept
        : errorMessage(std::move(str))
    {
    }
    virtual ~ConverterException() noexcept
    {
    }
    virtual const char *what() const noexcept override
    {
        return errorMessage.c_str();
    }

private:
    const std::string errorMessage;
};