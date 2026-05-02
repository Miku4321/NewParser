#ifndef TOKEN_HPP_
#define TOKEN_HPP_

#include <iostream>
#include <variant>
#include "dependencies/string_utils.hpp"

enum class TokenType
{
    NUMBER,
    OPERATOR,
    OPENING_BRACKET,
    CLOSING_BRACKET,
    INVALID_TOKEN
};

enum class OperatorAction
{
    ADD, SUB,
    MUL, DIV,
    POW, FAC,
    UNARY_SUB,
    NOT_AN_OPERATOR
};

class Token
{
public:

    // double - numbers
    // char   - operators and brackets
    std::variant<double, char> val;
    
    // By default we assume the token is a number
    enum TokenType      token_type      = TokenType     ::NUMBER;
    enum OperatorAction operator_action = OperatorAction::NOT_AN_OPERATOR;
    
    int precedence = 0;
    int arity = 0;

    Token (const std::variant<double, char>& p_val, const bool is_unary_minus = false)
    {
        val = p_val;
        
        // If it's not a number
        if (std::holds_alternative<char>(val))
        {
            char c_val = std::get<char>(val);
            
            setTokenType(c_val);
            
            if (token_type == TokenType::OPERATOR)
            {
                setOperatorProperties(c_val, is_unary_minus);
            }
        }
    }

    void setTokenType(const char& val)
    {
          if (isOperator(val)) { token_type = TokenType::OPERATOR; }
        else if (val == '(')   { token_type = TokenType::OPENING_BRACKET; }
        else if (val == ')')   { token_type = TokenType::CLOSING_BRACKET; }
        else                   { token_type = TokenType::INVALID_TOKEN; }
    }
 
    void setOperatorProperties(const char& val, const bool& is_unary_minus)
    {
        if (is_unary_minus) // Unary minus
        {
            operator_action = OperatorAction::UNARY_SUB;
            precedence = 3;
            arity = 1;
            return;
        }

        switch (val) // Everything else
        {
            case '+': operator_action = OperatorAction::ADD; precedence = 1; arity = 2; break;
            case '-': operator_action = OperatorAction::SUB; precedence = 1; arity = 2; break;
            case '*': operator_action = OperatorAction::MUL; precedence = 2; arity = 2; break;
            case '/': operator_action = OperatorAction::DIV; precedence = 2; arity = 2; break;

            case '^': operator_action = OperatorAction::POW; precedence = 4; arity = 2; break;
            case '!': operator_action = OperatorAction::FAC; precedence = 5; arity = 1; break;
        }
    }

    bool isOperator(const char& val)
    {
        switch (val)
        {
            case '+': case '-':
            case '*': case '/':
            case '^': case '!':
                return true;
            break;

            default:
                return false;
        }
    }

    std::string ValToString()
    {
        std::string val_str;
        
        if (token_type == TokenType::NUMBER)
        {
            val_str = std::to_string( std::get<double>(val) );
            sut::removeTrailingZeros( val_str );
        }
        else
        {
            val_str = std::get<char>(val);
        }

        return val_str;
    }

    void printData()
    {
        std::cout << "Value          : " << ValToString()        << '\n';
        std::cout << "Token type     : " << (int)token_type      << '\n';
        std::cout << "Operator action: " << (int)operator_action << '\n';
        std::cout << "Operator arity : " <<      arity           << '\n';
    }
};

#endif