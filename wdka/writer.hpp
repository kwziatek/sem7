#pragma once
#include <string>

struct WriterInt {
    int value;
    std::string log;
};

// unit: zanurza czystą wartość w obliczenie z pustym dziennikiem
inline WriterInt unit(int x) { return {x, ""}; }
// tell: dodaje wpis do dziennika (zwraca 0 jako wartość neutralną/dummy)
inline WriterInt tell(const std::string& msg) { return {0, msg}; }

// bind: składa obliczenie m typu WriterInt z funkcją f: int -> WriterInt
template <typename Func>
WriterInt bind(const WriterInt& m, Func f) {
    WriterInt next = f(m.value);
    return {next.value, m.log + next.log};
}