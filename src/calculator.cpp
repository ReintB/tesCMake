#include "calculator.h"
#include <cctype>
#include <sstream>
#include <stack>
#include <vector>
#include <cmath>

namespace {
    // Token types
    enum class TokType { Number, Op, LParen, RParen };

    struct Token {
        TokType type;
        std::string text;
        double value{};
    };

    // operator precedence
    int prec(char op) {
        if (op == '+' || op == '-') return 1;
        if (op == '*' || op == '/') return 2;
        return 0;
    }

    // tokenize input
    bool tokenize(const std::string &s, std::vector<Token> &out, std::string &err) {
        out.clear();
        size_t i = 0, n = s.size();
        while (i < n) {
            char c = s[i];
            if (isspace((unsigned char)c)) { ++i; continue; }
            if (c == '(') { out.push_back({TokType::LParen, "(", 0.0}); ++i; continue; }
            if (c == ')') { out.push_back({TokType::RParen, ")", 0.0}); ++i; continue; }
            if (c == '+' || c == '-' || c == '*' || c == '/') {
                // handle unary minus or plus as part of number if it's at start or after another operator or lparen
                bool isUnary = false;
                if ((c == '+' || c == '-') ) {
                    if (out.empty() || out.back().type == TokType::Op || out.back().type == TokType::LParen)
                        isUnary = true;
                }
                if (isUnary) {
                    // parse number with unary sign
                    size_t j = i+1; // start after sign
                    bool hasDigit = false;
                    while (j < n && (isdigit((unsigned char)s[j]) || s[j] == '.')) { hasDigit = true; j++; }
                    if (!hasDigit) { err = "Malformed unary operator"; return false; }
                    std::string numstr = s.substr(i, j-i);
                    try {
                        double val = std::stod(numstr);
                        out.push_back({TokType::Number, numstr, val});
                        i = j;
                        continue;
                    } catch (...) {
                        err = "Invalid number: " + numstr; return false;
                    }
                }
                out.push_back({TokType::Op, std::string(1, c), 0.0}); ++i; continue;
            }
            if (isdigit((unsigned char)c) || c == '.') {
                size_t j = i; while (j < n && (isdigit((unsigned char)s[j]) || s[j] == '.')) ++j;
                std::string numstr = s.substr(i, j-i);
                try { double val = std::stod(numstr); out.push_back({TokType::Number, numstr, val}); }
                catch (...) { err = "Invalid number: " + numstr; return false; }
                i = j; continue;
            }
            // unknown char
            err = std::string("Unexpected character: ") + c;
            return false;
        }
        return true;
    }

    // shunting-yard: to RPN
    bool toRPN(const std::vector<Token> &tokens, std::vector<Token> &out, std::string &err) {
        std::stack<Token> ops;
        for (const auto &t: tokens) {
            if (t.type == TokType::Number) out.push_back(t);
            else if (t.type == TokType::Op) {
                while (!ops.empty() && ops.top().type == TokType::Op &&
                    ((prec(ops.top().text[0]) > prec(t.text[0])) ||
                    (prec(ops.top().text[0]) == prec(t.text[0])))) {
                    out.push_back(ops.top()); ops.pop();
                }
                ops.push(t);
            } else if (t.type == TokType::LParen) ops.push(t);
            else if (t.type == TokType::RParen) {
                bool found = false;
                while (!ops.empty()) {
                    if (ops.top().type == TokType::LParen) { found = true; ops.pop(); break; }
                    out.push_back(ops.top()); ops.pop();
                }
                if (!found) { err = "Mismatched parentheses"; return false; }
            }
        }
        while (!ops.empty()) {
            if (ops.top().type == TokType::LParen || ops.top().type == TokType::RParen) { err = "Mismatched parentheses"; return false; }
            out.push_back(ops.top()); ops.pop();
        }
        return true;
    }

    bool evalRPN(const std::vector<Token> &rpn, double &out, std::string &err) {
        std::stack<double> st;
        for (const auto &t: rpn) {
            if (t.type == TokType::Number) st.push(t.value);
            else if (t.type == TokType::Op) {
                if (st.size() < 2) { err = "Malformed expression"; return false; }
                double b = st.top(); st.pop();
                double a = st.top(); st.pop();
                char op = t.text[0];
                double r = 0.0;
                if (op == '+') r = a + b;
                else if (op == '-') r = a - b;
                else if (op == '*') r = a * b;
                else if (op == '/') {
                    if (b == 0.0) { err = "Division by zero"; return false; }
                    r = a / b;
                } else { err = "Unknown op"; return false; }
                if (!std::isfinite(r)) { err = "Numeric overflow/NaN"; return false; }
                st.push(r);
            } else { err = "Unexpected token in RPN"; return false; }
        }
        if (st.size() != 1) { err = "Malformed expression"; return false; }
        out = st.top(); return true;
    }
}

bool Calculator::evaluate(const std::string &expr, double &out) {
    std::vector<Token> tokens, rpn;
    std::string err;
    if (!tokenize(expr, tokens, err)) return false;
    if (!toRPN(tokens, rpn, err)) return false;
    double res;
    if (!evalRPN(rpn, res, err)) return false;
    out = res; return true;
}
