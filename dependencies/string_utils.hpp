#ifndef STRING_UTILS_HPP_
#define STRING_UTILS_HPP_

#include <string>
#include <algorithm>

namespace sut // Stands for "String UTilities"
{

inline void removeTrailingZeros(std::string& str)
{
    if (str.find('.') != std::string::npos) { 
        str.erase ( str.find_last_not_of('0') + 1, std::string::npos );
    }

    str.erase ( str.find_last_not_of('.') + 1, std::string::npos );
}

inline void removeSpaces(std::string& str)
{
    str.erase(std::remove_if(str.begin(), str.end(), ::isspace), str.end());
}

inline void toLowerCase(std::string& str)
{
    transform(str.begin(), str.end(), str.begin(), [](unsigned char c) { return std::tolower(c); });
}

inline void toUpperCase(std::string& str)
{
    transform(str.begin(), str.end(), str.begin(), [](unsigned char c) { return std::toupper(c); });
}

// Converts a number to a string, but automatically trims the leading zeros
template<typename T>
std::string convertStr(const T& val)
{
    std::string result = std::to_string(val);
    removeTrailingZeros(result);

    return result;
}

template <typename T, typename Y>
std::string RightMargin(T& largest_num, Y& current_num)
{
    const size_t length_of_biggest_num = getNumberLength(largest_num);
    const size_t length_of_current_num = getNumberLength(current_num);

    const size_t whitespace_length = length_of_biggest_num - length_of_current_num;
    std::string whitespace (whitespace_length, ' ');

    return whitespace;
}

}

#endif