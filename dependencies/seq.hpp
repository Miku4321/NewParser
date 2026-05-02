#ifndef ESCAPE_SEQ_HPP_
#define ESCAPE_SEQ_HPP_

#include <iostream>
#include <string>
#include <cstdint>
#include <algorithm>

namespace seq
{

// Utilities
const std::string ERASE_SCREEN = "\033[2J\033[H";
const std::string ERASE_LINE   = "\033[2K";
const std::string RESET        = "\033[0m";
const        char bell         = '\7';

// Cursor - Utilites
const std::string HIDE_CURSOR = "\x1b[?25l";
const std::string SHOW_CURSOR = "\x1b[?25h";
const std::string SAVE_CURSOR = "\0337";

// Cursor - Move
const std::string MOVE_CURSOR_TO_SAVE = "\0338";
const std::string MOVE_CURSOR_ORIGIN  = "\033[H";
const std::string MOVE_CURSOR_HOME    = "\033[0G"; //The '0' here can be any number

// colors
const std::string BLACK   = "\033[30m";
const std::string RED     = "\033[31m";
const std::string GREEN   = "\033[32m";
const std::string YELLOW  = "\033[33m";
const std::string BLUE    = "\033[34m";
const std::string MAGENTA = "\033[35m";
const std::string CYAN    = "\033[36m";
const std::string WHITE   = "\033[37m";

// colors - Background
const std::string BG_BLACK   = "\033[40m";
const std::string BG_RED     = "\033[41m";
const std::string BG_GREEN   = "\033[42m";
const std::string BG_YELLOW  = "\033[43m";
const std::string BG_BLUE    = "\033[44m";
const std::string BG_MAGENTA = "\033[45m";
const std::string BG_CYAN    = "\033[46m";
const std::string BG_WHITE   = "\033[47m";

// Bright colors
const std::string B_BLACK   = "\033[90m";
const std::string B_RED     = "\033[91m";
const std::string B_GREEN   = "\033[92m";
const std::string B_YELLOW  = "\033[93m";
const std::string B_BLUE    = "\033[94m";
const std::string B_MAGENTA = "\033[95m";
const std::string B_CYAN    = "\033[96m";
const std::string B_WHITE   = "\033[97m";

// Bright colors - Background
const std::string BG_B_BLACK   = "\033[100m";
const std::string BG_B_RED     = "\033[101m";
const std::string BG_B_GREEN   = "\033[102m";
const std::string BG_B_YELLOW  = "\033[103m";
const std::string BG_B_BLUE    = "\033[104m";
const std::string BG_B_MAGENTA = "\033[105m";
const std::string BG_B_CYAN    = "\033[106m";
const std::string BG_B_WHITE   = "\033[107m";

inline void enableUTF_8() {
    system("chcp 65001 > nul");
}

// Print custom color with parameters
// Must be paired with std::cout to change color
inline std::string fg_color(const int& r, const int& g, const int& b) {
    return "\033[38;2;" + std::to_string(r) + ';' + std::to_string(g) + ';' + std::to_string(b) + "m";
}

inline std::string bg_color(const int& r, const int& g, const int& b) {
    return "\033[48;2;" + std::to_string(r) + ';' + std::to_string(g) + ';' + std::to_string(b) + "m";
}

inline std::string setCursPos(const int& x, const int& y) {
    return "\033[" + std::to_string(y) + ';' + std::to_string(x) + 'H';
}

inline std::string cursUp(const int& rows) {
    return "\033[" + std::to_string(rows) + 'A';
}

inline std::string cursDown(const int& rows) {
    return "\033[" + std::to_string(rows) + 'B';
}

inline std::string cursRight(const int& columns) {
    return "\033[" + std::to_string(columns) + 'C';
}

inline std::string cursLeft(const int& columns) {
    return "\033[" + std::to_string(columns) + 'D';
}

// Changes the color by increasing the code by '10'
inline std::string fg_to_bg(std::string &color)
{
    size_t digit_pos = color.size() - 3;

    if (color[digit_pos] == '3') 
    {
        color[digit_pos] = '4';
    }
    else if (color[digit_pos] == '9')
    {
        color[digit_pos] = '1';
        color.insert(digit_pos + 1, "0");
    }

    return color;
}

inline void setConsoleTitle(const std::string& title)
{
    enableUTF_8();
    std::cout << "\033]0;" << title << "\007";
}

}

#endif

/*
template<typename... Args>
void print(Color color, const Args&... args)
{
    std::cout << rgb(color);
    (std::cout << ... << args);
    std::cout << RESET;
}
*/