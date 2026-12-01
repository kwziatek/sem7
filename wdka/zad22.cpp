#include <iostream>
#include <vector>
#include <cassert>

// Dodawanie n pierwszych wyrazów szeregów formalnych (czas: O(n))
template <typename T>
std::vector<T> add_series(const std::vector<T>& alpha, const std::vector<T>& beta) {
    assert(alpha.size() == beta.size());
    size_t n = alpha.size();
    std::vector<T> result(n);

    for (size_t k = 0; k < n; ++k) {
        result[k] = alpha[k] + beta[k];
    }

    return result;
}

// Mnożenie n pierwszych wyrazów szeregów formalnych - splot Cauchy'ego (czas: O(n^2))
template <typename T>
std::vector<T> mul_series(const std::vector<T>& alpha, const std::vector<T>& beta) {
    assert(alpha.size() == beta.size());
    size_t n = alpha.size();
    std::vector<T> result(n, T(0));

    for (size_t k = 0; k < n; ++k) {
        for (size_t i = 0; i <= k; ++i) {
            result[k] += alpha[i] * beta[k - i];
        }
    }

    return result;
}

template <typename T>
void print_series(const std::string& name, const std::vector<T>& s) {
    std::cout << name << " = ";
    for (size_t i = 0; i < s.size(); ++i) {
        std::cout << s[i] << (i > 0 ? "X^" + std::to_string(i) : "");
        if (i + 1 < s.size()) std::cout << " + ";
    }
    std::cout << " + O(X^" << s.size() << ")\n";
}

int main() {
    // Przykładowe szeregi:
    // alpha(X) = 1 + 2X + 3X^2 + 4X^3 + ... (alpha_0 = 1 != 0)
    // beta(X)  = 2 - 1X + 0X^2 + 5X^3 + ...
    std::vector<double> alpha = {1.0, 2.0, 3.0, 4.0};
    std::vector<double> beta  = {2.0, -1.0, 0.0, 5.0};

    std::vector<double> sum = add_series(alpha, beta);
    std::vector<double> prod = mul_series(alpha, beta);

    print_series("alpha", alpha);
    print_series("beta ", beta);
    std::cout << "---\n";
    print_series("alpha + beta", sum);
    print_series("alpha * beta", prod);

    return 0;
}