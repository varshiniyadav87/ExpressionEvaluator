/*
 * expression_evaluator.cpp
 *
 * Source file — defines (implements) all methods declared in the .h file.
 *
 * This is where the actual logic lives.
 * The :: operator means "this method belongs to ExpressionEvaluator class"
 */

#include "expression_evaluator.h"  // include our own header
#include <stdexcept>               // for std::runtime_error

// ─────────────────────────────────────────────
// Constructor
// Called when object is created: ExpressionEvaluator e("3+5");
// ─────────────────────────────────────────────
ExpressionEvaluator::ExpressionEvaluator(std::string input) {
    expr = input;
}

// ─────────────────────────────────────────────
// precedence()
// Returns priority of operator.
// * and / = 2 (higher), + and - = 1 (lower)
// This is how BODMAS is enforced.
// ─────────────────────────────────────────────
int ExpressionEvaluator::precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

// ─────────────────────────────────────────────
// applyOperator()
// Pops 2 numbers and 1 operator from stacks,
// applies operation, pushes result back.
//
// Example: stack has [3, 5], operator is '+'
//          → pops 5 (b), pops 3 (a), does 3+5=8
//          → pushes 8 back
// ─────────────────────────────────────────────
void ExpressionEvaluator::applyOperator(std::stack<double>& num_stack,
                                         std::stack<char>&   op_stack) {

    if (num_stack.size() < 2 || op_stack.empty()) {
        throw std::runtime_error("Invalid expression");
    }

    double b  = num_stack.top(); num_stack.pop();  // right operand
    double a  = num_stack.top(); num_stack.pop();  // left operand
    char   op = op_stack.top();  op_stack.pop();   // operator

    double result = 0;

    if      (op == '+') result = a + b;
    else if (op == '-') result = a - b;
    else if (op == '*') result = a * b;
    else if (op == '/') {
        if (b == 0)
            throw std::runtime_error("Division by zero!");
        result = a / b;
    }

    num_stack.push(result);
}

// ─────────────────────────────────────────────
// evaluate()
// Main method — scans expression character by character.
//
// Two-Stack Algorithm:
//   num_stack → stores numbers (operands)
//   op_stack  → stores operators
//
// Key rule: before pushing a new operator,
// resolve all operators of equal/higher precedence first.
// ─────────────────────────────────────────────
double ExpressionEvaluator::evaluate() {

    std::stack<double> num_stack;
    std::stack<char>   op_stack;

    int i = 0;

    while (i < (int)expr.size()) {

        char ch = expr[i];

        // skip whitespace
        if (ch == ' ') { i++; continue; }

        // ── Number: read full multi-digit number ──
        if (ch >= '0' && ch <= '9') {
            double num = 0;
            while (i < (int)expr.size() && expr[i] >= '0' && expr[i] <= '9') {
                num = num * 10 + (expr[i] - '0');
                i++;
            }
            num_stack.push(num);
            continue;
        }

        // ── Open parenthesis: push as marker ──
        else if (ch == '(') {
            op_stack.push(ch);
        }

        // ── Close parenthesis: resolve until matching '(' ──
        else if (ch == ')') {
            while (!op_stack.empty() && op_stack.top() != '(') {
                applyOperator(num_stack, op_stack);
            }
            if (op_stack.empty())
                throw std::runtime_error("Mismatched parentheses!");
            op_stack.pop(); // discard the '('
        }

        // ── Operator: resolve higher/equal precedence first ──
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
            while (!op_stack.empty() &&
                   op_stack.top() != '(' &&
                   precedence(op_stack.top()) >= precedence(ch)) {
                applyOperator(num_stack, op_stack);
            }
            op_stack.push(ch);
        }

        else {
            throw std::runtime_error(std::string("Unknown character: ") + ch);
        }

        i++;
    }

    // resolve any remaining operators
    while (!op_stack.empty()) {
        if (op_stack.top() == '(')
            throw std::runtime_error("Mismatched parentheses!");
        applyOperator(num_stack, op_stack);
    }

    if (num_stack.size() != 1)
        throw std::runtime_error("Invalid expression!");

    return num_stack.top();
}
