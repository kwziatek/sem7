#include <iostream>
#include <string>
#include "writer.hpp"


// Szablonowy operator >>= eliminujący niejednoznaczność kompilatora
template <typename Func>
WriterInt operator>>=(const WriterInt& m, Func f) {
    return bind(m, f);
}

WriterInt add(int a, int x) {
    int res = x + a;
    std::string entry = std::to_string(x) + " + " + std::to_string(a) + " = " + std::to_string(res) + "\n";
    return {res, entry};
}

WriterInt mul(int a, int x) {
    int res = x * a;
    std::string entry = std::to_string(x) + " * " + std::to_string(a) + " = " + std::to_string(res) + "\n";
    return {res, entry};
}

WriterInt square(int x) {
    int res = x * x;
    std::string entry = std::to_string(x) + "^2 = " + std::to_string(res) + "\n";
    return {res, entry};
}

int main() {
    WriterInt calc = unit(5);
    calc = bind(calc, [](int x) {
        return bind(tell("Start od wartosci: " + std::to_string(x) + "\n"), [x](int) { return unit(x); });
    });
    calc = bind(calc, [](int x) { return add(2, x); });
    calc = bind(calc, [](int x) { return mul(3, x); });
    calc = bind(calc, square);

    std::cout << "Wynik koncowy: " << calc.value << "\n";
    std::cout << "Slad obliczen:\n" << calc.log;

    return 0;
}