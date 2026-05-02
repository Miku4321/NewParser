#ifndef GENERAL_UTILS_HPP_
#define GENERAL_UTILS_HPP_

#include <iostream>
#include <vector>
#include <algorithm>
#include <cxxabi.h>

#ifdef _WIN32
    #include <windows.h>
#endif

// Debugging tools
#define printVar(a) (std::cout << #a << " = " << a)
#define printVal(a) (std::cout << a)
#define printName(a) (std::cout << #a)

namespace gut // Stands for "General UTilities"
{

#ifdef _WIN32
    inline void maximizeConsole()
    {
        HWND hWnd = GetConsoleWindow();
        ShowWindow(hWnd,SW_SHOWMAXIMIZED);
    }
#endif

template<typename T>
std::string type_name()
{
    int status;
    std::string tname = typeid(T).name();
    char *demangled_name = abi::__cxa_demangle(tname.c_str(), NULL, NULL, &status);
    if(status == 0) {
        tname = demangled_name;
        std::free(demangled_name);
    }   
    return tname;
}

template<typename T>
void printVec(const std::vector<T>& vec, const std::string& separator = ", ")
{
    if (vec.empty()) { return; }

    auto         first  = vec.begin();
    auto second_to_last = vec.end()-1;

    std::for_each(first, second_to_last, [&separator](const T& element)
    {
        std::cout << element << separator;
    });

    std::cout << vec.back() << std::endl;
}

// Finds the element in a vector either by position or name
template <typename T, typename Getter>
size_t find_element(std::vector<T>& vec, const std::string& desired_element, Getter get_name)
{
    size_t position;

    if (isdigit(desired_element[0])) // If search by position
    {
        // - 1, because index starts from 0, but humans start from 1
        position = stoi(desired_element) - 1;

        if (position >= vec.size()) {
            std::cout << "Out of range!\n";
        }
    }
    else // If search by name
    {
        auto it = find_if(vec.begin(), vec.end(), [&desired_element, &get_name](const auto& p) 
        {
            return get_name(p) == desired_element;
        });

        position = std::distance(vec.begin(), it);

        if (position >= vec.size()) {
            std::cout << "Element not found!\n";
        }
    }

    return position;
}

}

#endif