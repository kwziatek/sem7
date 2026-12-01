#pragma once
#include <string>

struct WriterInt {
    int value;
    std::string log;
};

inline WriterInt unit(int x) { return {x, ""}; }
inline WriterInt tell(const std::string& msg) { return {0, msg}; }

template <typename Func>
WriterInt bind(const WriterInt& m, Func f) {
    WriterInt next = f(m.value);
    return {next.value, m.log + next.log};
}