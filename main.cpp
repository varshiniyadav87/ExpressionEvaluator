/*
 * main.cpp
 *
 * Entry point of the program.
 * This file ONLY handles user input/output.
 * All logic is inside ExpressionEvaluator class.
 *
 * This separation is good OOP design:
 *   main.cpp   → UI / interaction
 *   expression_evaluator.cpp → logic
 *   expression_evaluator.h  → interface/contract
 */

#include <iostream>
#include "expression_evaluator.h"  // include our class

int main() {

    std::cout << "==============================\n";
    std::cout << "    Expression Evaluator\n";
    std::cout << "==============================\n";
    std::cout << "Supports: +  -  *  /  and ( )\n";
    std::cout << "Type 'exit' to quit.\n\n";

    while (true) {

        std::string input;
        std::cout << "Enter Expression : ";
        std::getline(std::cin, input);  // read full line with spaces

        if (input == "exit") break;
        if (input.empty())   continue;

        // Create object — constructor sets the expression
        ExpressionEvaluator evaluator(input);

        // try-catch — handle bad expressions gracefully
        try {
            double result = evaluator.evaluate();
            std::cout << "= " << result << "\n\n";
        }
        catch (const std::runtime_error& e) {
            std::cout << "Error: " << e.what() << "\n\n";
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}
