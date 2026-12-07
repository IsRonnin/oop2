#include "Money.h"

#include <iostream>

using std::cin;
using std::cout;
using std::optional;

void printResult(const char* label, const optional<Money>& result) {
    cout << label;
    if (result) {
        cout << *result;
    } else {
        cout << "Invalid operation";
    }
    cout << '\n';
}

int main() {
    Money first;
    Money second;
    int factor{};
    cout << "Enter two amounts and an integer factor: ";
    if (!(cin >> first >> second >> factor)) {
        return 1;
    }

    printResult("Sum: ", first + second);
    printResult("Difference: ", first - second);
    printResult("Product: ", first * factor);
    printResult("Quotient: ", first / factor);
    cout << "First " << (first == second ? "=" : first < second ? "<" : ">")
         << " second\n";
}
