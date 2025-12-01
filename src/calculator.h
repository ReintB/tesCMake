#pragma once
#include <string>

// Simple calculator core: parse and evaluate arithmetic expressions with
// + - * / and parentheses. Returns std::nullopt on parse/eval error.
class Calculator {
public:
    // Evaluate an expression (e.g. "1+2*(3-4)/5").
    // Returns true on success and writes result into 'out'. Returns false on parse/eval error.
    static bool evaluate(const std::string &expr, double &out);
};
