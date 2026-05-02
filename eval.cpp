#include <iostream>
#include "dependencies/fio.hpp"
#include "dependencies/stack_utils.hpp"
#include "expression.hpp"

int main()
{  
    std::string expr_str;

    while (true)
    {
        // Ask user for the expression
        std::cout << "> ";
        fio::promptStr(expr_str);

        if (expr_str == "exit") { break; }

        Expression new_expr(expr_str);                // Create object
        new_expr.tokenize();                          // Tokenize the string expression into infix
        parse(new_expr.infix, new_expr.postfix);      // Parse the infix expression into postfix
        new_expr.result = evaluate(new_expr.postfix); // Evaluate and save result

        // Custom print instruction
        auto printTokenData  = [](Token val){ val.printData(); std::cout << '\n';    }; // Print Token's data in detail
        auto printTokenValue = [](Token val){ std::cout << val.ValToString() << ' '; }; // Print just Token's value

        // Uncomment to get more data about each token
        // stut::printQueue(new_expr.infix, printTokenData);

        std::cout << "  Infix: ";
        stut::printQueue<Token>(new_expr.infix, printTokenValue);

        std::cout << "Postfix: ";
        stut::printQueue(new_expr.postfix, printTokenValue);
        
        std::cout << '\n';
        std::cout << expr_str << " = " << new_expr.result << "\n\n";
    }

    system("pause");
    return 0;
}

/*
TODO:
- Fix eventual bugs
- Add unary addition
- add other operators
- Add variables
- Add functions
- Add error checking
*/
