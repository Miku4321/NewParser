#ifndef STACK_UTILS_HPP_
#define STACK_UTILS_HPP_

#include <stack>
#include <queue>
#include <typeinfo>
namespace stut
{

// Transfer from a stack to a queue/stack
template<typename T, typename Container_destination>
void transferFromStack(std::stack<T>& origin, Container_destination& destination)
{
    if (origin.empty()) { std::cerr << "Origin container is empty!"; return; }

    T val = origin.top();
    
    destination.push(val);
    origin.pop();
}

// Transfer from a queue to a queue/stack
template<typename T, typename Container_destination>
void transferFromQueue(std::queue<T>& origin, Container_destination& destination)
{
    if (origin.empty()) { std::cerr << "Origin container is empty!"; return; }

    T val = origin.front();
    
    destination.push(val);
    origin.pop();
}

template<typename T>
void reverseStack(std::stack<T>& stack1)
{
    std::stack<T> stack1_copy = stack1; // Transfer stack1's contents to the copy
    stack1 = std::stack<T>();           // Clear stack1

    // Refill stack1 in reverse order
    while (!stack1_copy.empty())
    {
        transfer(stack1_copy, stack1);
    }
}

// Without lambda
template<typename T>
void printStack(const std::stack<T>& stack_to_print)
{
    auto default_print_instruction = [](T& val){ std::cout << val << ' '; };
    printStack(stack_to_print, default_print_instruction);
}
// With lambda
template<typename T, typename Lambda>
void printStack(std::stack<T> stack_to_print,
                const Lambda& custom_print_instruction)
{
    while (!stack_to_print.empty())
    {
        T current_top = stack_to_print.top();
        custom_print_instruction(current_top);
        stack_to_print.pop();
    }
    std::cout << '\n';
}

// Without lambda
template<typename T>
void printQueue(const std::queue<T>& queue_to_print)
{
    auto default_print_instruction = [](T& val){ std::cout << val << ' '; };
    printQueue(queue_to_print, default_print_instruction);
}
// With lambda
template<typename T, typename Lambda>
void printQueue(std::queue<T> queue_to_print,
                const Lambda& custom_print_instruction)
{
    while (!queue_to_print.empty())
    {
        T current_top = queue_to_print.front();
        custom_print_instruction(current_top);
        queue_to_print.pop();
    }
    std::cout << '\n';
}

}

#endif