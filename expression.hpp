#ifndef EXPRESSION_HPP_
#define EXPRESSION_HPP_

#include <iostream>
#include <math.h>
#include <vector>
#include <stack>
#include <queue>
#include "dependencies/stack_utils.hpp"
#include "token.hpp"

bool isNewPrecedenceLower(const std::queue<Token>& infix_copy, const std::stack<Token>& operands)
{
    int new_operand_precedence = infix_copy.front().precedence;
    int old_operand_precedence =   operands.top()  .precedence;

    return new_operand_precedence < old_operand_precedence;
}

bool isUnaryMinus(std::string& input_expr, char*& it)
{
    char it_val = *it;

    if (it_val != '-')
    {
        return false;
    }
    if (it == &input_expr.front() || it == &input_expr.back())
    {
        return true;
    }

    char prev_it_val = *(it-1);
    char next_it_val = *(it+1);

    bool is_prev_number = isdigit(prev_it_val);
    bool is_next_number = isdigit(next_it_val);

    bool is_prev_closing_bracket = (prev_it_val == ')');
    bool is_next_opening_bracket = (next_it_val == '(');
    
    if ((is_prev_number || is_prev_closing_bracket) &&
        (is_next_number || is_next_opening_bracket))
    {
        return false;
    }
    
    return true;
}

class Expression
{
public:

    std::string input_expr;
    double result = NAN;

    std::queue<Token>   infix; // "( 3 + 5 )"
    std::queue<Token> postfix; // "3 5 +"

    Expression (std::string p_input_expr)
        :
        input_expr{p_input_expr}
    { }

    void tokenize()
    {
        // Remove every space
        input_expr.erase(
            std::remove_if(input_expr.begin(), input_expr.end(), ::isspace),
            input_expr.end()
        );

        char* it  = &input_expr.front();
        char* end = &input_expr.back() + 1;

        while (it != end)
        {
            char it_val = *it;

            if (isdigit(it_val))
            {
                // strtod() makes the 'it' pointer immediately jump to the place after the number
                double token_val = strtod(it, &it);
                infix.emplace(token_val);
            }
            else
            {
                bool is_unary_minus = isUnaryMinus(input_expr, it);

                infix.emplace(it_val, is_unary_minus);
                it++;
            }
        }
    }
};

// infix can't change, postfix must change
// former is passed by copy, the latter by reference
void parse(std::queue<Token> infix, std::queue<Token>& postfix)
{
    std::stack<Token> operators;

    while (!infix.empty())
    {
        Token infix_top = infix.front();

        switch (infix_top.token_type)
        {
            case TokenType::NUMBER:
                stut::transferFromQueue(infix, postfix);
                break;

            case TokenType::OPERATOR:
                while (!operators.empty() && isNewPrecedenceLower(infix, operators))
                {
                    stut::transferFromStack(operators, postfix);
                }
                
                stut::transferFromQueue(infix, operators);
                break;

            case TokenType::OPENING_BRACKET:
                stut::transferFromQueue(infix, operators);
                break;

            case TokenType::CLOSING_BRACKET:
                infix.pop(); // Pop the ')'
                
                // Transfer every operator inside of the bracket
                while (operators.top().token_type != TokenType::OPENING_BRACKET)
                {
                    stut::transferFromStack(operators, postfix);
                }

                operators.pop(); // Pop the '('
                break;

            default: std::cerr << "Invalid token encountered?\n";
        }
    }

    // Flush remaining operators
    while (!operators.empty())
    {
        stut::transferFromStack(operators, postfix);
    }
}

double evaluate(std::queue<Token> postfix)
{
    std::stack<Token> placeholder;

    while(!postfix.empty())
    {
        Token current_token = postfix.front();

        if (current_token.token_type == TokenType::NUMBER)
        {
            stut::transferFromQueue(postfix, placeholder);
        }
        else if (current_token.token_type == TokenType::OPERATOR)
        {
            std::vector<double> numbers;

            // Fetch the appropiate amount of numbers for the operator
            // Depending on the arity
            int counter = current_token.arity - 1;
            while (counter > 0)
            {
                double nth_number = std::get<double>(placeholder.top().val);
                numbers.push_back( nth_number );
                
                placeholder.pop();
                counter--;
            }
            double last_number = std::get<double>(placeholder.top().val);
            numbers.push_back( last_number );

            switch (current_token.operator_action)
            {
                // Remember to respect the order
                case OperatorAction::ADD: placeholder.top().val = numbers[1] + numbers[0]; break;
                case OperatorAction::SUB: placeholder.top().val = numbers[1] - numbers[0]; break;
                case OperatorAction::MUL: placeholder.top().val = numbers[1] * numbers[0]; break;
                case OperatorAction::DIV: placeholder.top().val = numbers[1] / numbers[0]; break;

                case OperatorAction::POW: placeholder.top().val =    pow(numbers[1], numbers[0]); break;
                case OperatorAction::FAC: placeholder.top().val = tgamma(numbers[0] + 1        ); break;
                // trick: tgamma(n+1) = factorial(n)

                case OperatorAction::UNARY_SUB: placeholder.top().val = numbers[0] * -1; break;
            }

            postfix.pop(); // Pop the operator
        }
    }

    if (placeholder.size() != 1)
    {
        std::cerr << "The placeholder stack needs to have exactly one numeric Token at the end of evaluation!\n";
        std::cerr << "Tokenization, parsing, evaluation, or some other proccess went wrong!\n";
    }
    
    // Save the final result
    return std::get<double>(placeholder.top().val);
}

#endif

// Shunting yard algorithm:
//
// 
// Switch: If at the infix's top you meet:
// a) A number:
//      Number goes from infix to postfix.
// b) An operator:
//      Move every operator form placeholder to postfix,
//      until you encounter one of priority that is not higher than the operator in the infix.
//      Operator goes from infix to placeholder.
// c) An opening bracket:
//      Opening bracket goes from infix to placeholder.
// d) A closing bracket:
//      Pop the closing bracket.
//      Move every operator from placeholder to postfix, until you meet an opening bracket.
//      Pop the opening bracket.
//
// Repeat the 'Switch' instruction till infix gets empty.
// Once done, reverse the postfix stack

// Consider:
// https://www.geeksforgeeks.org/cpp/how-to-split-string-by-delimiter-in-cpp/