/*
 * expression_evaluator.h
 *
 * Header file — declares the ExpressionEvaluator class.
 *
 * In C++, the DECLARATION (what exists) goes in .h
 * and the DEFINITION (how it works) goes in .cpp
 *
 * This is like the "blueprint" of the class.
 * Anyone who wants to use this class just includes this file.
 */

#ifndef EXPRESSION_EVALUATOR_H   // include guard — prevents double inclusion
#define EXPRESSION_EVALUATOR_H   // (same concept as #pragma once)

#include <string>   // for std::string
#include <stack>    // for std::stack

class ExpressionEvaluator {

private:
    std::string expr;   // the expression to evaluate

    // helper method declarations (defined in .cpp)
    int  precedence(char op);
    void applyOperator(std::stack<double>& num_stack,
                       std::stack<char>&   op_stack);

public:
    // Constructor declaration
    ExpressionEvaluator(std::string input);

    // Main evaluate method declaration
    double evaluate();
};

#endif // EXPRESSION_EVALUATOR_H
