#include "../src/calculator.h"
#include <iostream>
#include <cmath>

int main() {
    struct Case { const char* expr; double want; } cases[] = {
        {"1+2", 3.0},
        {"2*3+4", 10.0},
        {"2*(3+4)", 14.0},
        {"3+4*2/(1-5)", 1.0},
        {"-5+8", 3.0},
        {"(1+1)*2.5", 5.0},
    };
    bool ok = true;
    for (auto &c: cases) {
        double gotVal = 0.0;
        bool okEval = Calculator::evaluate(c.expr, gotVal);
        if (!okEval) { std::cout << "FAIL evaluate: " << c.expr << " => parse error\n"; ok = false; continue; }
        double got = gotVal;
        if (std::fabs(got - c.want) > 1e-9) { std::cout << "FAIL: " << c.expr << " got=" << got << " want=" << c.want << "\n"; ok = false; }
    }
    if (!ok) return 2;
    std::cout << "All tests passed\n";
    return 0;
}
