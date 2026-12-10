#include "CharacterSet.h"

CharacterSet::CharacterSet()
    : BooleanVector(NUM_CHARS, false)
{
}

CharacterSet::CharacterSet(const char* string)
    : BooleanVector(NUM_CHARS, false)
{
    if (string == nullptr)
    {
        return;
    }

    size_t length = std::strlen(string);
    for (size_t i = 0; i < length; ++i)
    {
        uint8_t index = static_cast<uint8_t>(string[i]);
        setValue(index, true);
    }
}

void CharacterSet::outputToConsole() const
{
    std::cout << *this;
}

void CharacterSet::inputFromConsole()
{
    std::cin >> *this;
}

bool CharacterSet::contains(const char symbol) const
{
    uint8_t index = static_cast<uint8_t>(symbol);
    return BooleanVector::operator[](index);
}

uint32_t CharacterSet::getCardinality() const
{
    return weight();
}

char CharacterSet::findMin() const
{
    assert(getCardinality() > 0 && "CharacterSet is empty.");
    for (uint32_t i = 0; i < NUM_CHARS; ++i)
    {
        if (getBit(i))
        {
            return static_cast<char>(i);
        }
    }
    return '\0';
}

char CharacterSet::findMax() const
{
    assert(getCardinality() > 0 && "CharacterSet is empty.");
    for (int i = static_cast<int>(NUM_CHARS) - 1; i >= 0; --i)
    {
        if (getBit(static_cast<uint32_t>(i)))
        {
            return static_cast<char>(i);
        }
    }
    return '\0';
}

bool CharacterSet::operator==(const CharacterSet& other) const
{
    return BooleanVector::operator==(other);
}

bool CharacterSet::operator!=(const CharacterSet& other) const
{
    return !(*this == other);
}


CharacterSet CharacterSet::operator|(const CharacterSet& other) const
{
    CharacterSet result(*this);
    result |= other;
    return result;
}

CharacterSet& CharacterSet::operator|=(const CharacterSet& other)
{
    BooleanVector::operator|=(other);
    return *this;
}

CharacterSet CharacterSet::operator/(const CharacterSet& other) const
{
    CharacterSet result(*this);
    result /= other;
    return result;
}

CharacterSet& CharacterSet::operator/=(const CharacterSet& other)
{
    BooleanVector::operator&=(~other);
    return *this;
}

CharacterSet CharacterSet::operator&(const CharacterSet& other) const
{
    CharacterSet result(*this);
    result &= other;
    return result;
}

CharacterSet& CharacterSet::operator&=(const CharacterSet& other)
{
    BooleanVector::operator&=(other);
    return *this;
}

CharacterSet CharacterSet::operator~() const
{
    CharacterSet result(*this);
    result.invertAll();
    return result;
}

CharacterSet CharacterSet::operator+(const char symbol) const
{
    CharacterSet result(*this);
    result += symbol;
    return result;
}

CharacterSet& CharacterSet::operator+=(const char symbol)
{
    uint8_t index = static_cast<uint8_t>(symbol);
    setValue(index, true);
    return *this;
}

CharacterSet CharacterSet::operator-(const char symbol) const
{
    CharacterSet result(*this);
    result -= symbol;
    return result;
}

CharacterSet& CharacterSet::operator-=(const char symbol)
{
    uint8_t index = static_cast<uint8_t>(symbol);
    setValue(index, false);
    return *this;
}

std::istream& operator>>(std::istream& inputStream, CharacterSet& charSet)
{
    std::string buffer;
    if (inputStream >> buffer)
    {
        charSet = CharacterSet(buffer.c_str());
    }
    return inputStream;
}

std::ostream& operator<<(std::ostream& outputStream, const CharacterSet& charSet)
{
    outputStream << "{ ";
    bool isFirst = true;

    for (uint32_t i = 0; i < 256; ++i)
    {
        if (charSet.getBit(i))
        {
            if (!isFirst)
            {
                outputStream << ", ";
            }
            outputStream << "'" << static_cast<char>(i) << "'";
            isFirst = false;
        }
    }

    outputStream << " }";
    return outputStream;
}
