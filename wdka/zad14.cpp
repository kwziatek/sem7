#include <iostream>
#include <vector>
#include <complex>
#include <cmath>
#include <iomanip>

using Complex = std::complex<double>;
const double PI = std::acos(-1.0);

// Dyskretna Transformata Fouriera (DFT) w czasie O(n^2)
std::vector<Complex> dft(const std::vector<Complex>& x) {
    size_t n = x.size();
    std::vector<Complex> X(n);

    for (size_t k = 0; k < n; ++k) {
        Complex sum(0.0, 0.0);
        for (size_t j = 0; j < n; ++j) {
            double angle = -2.0 * PI * k * j / n;
            // std::polar(1.0, angle) to odpowiednik cos(angle) + i * sin(angle)
            sum += x[j] * std::polar(1.0, angle);
        }
        X[k] = sum;
    }

    return X;
}

// Odwrotna Dyskretna Transformata Fouriera (IDFT) w czasie O(n^2)
std::vector<Complex> idft(const std::vector<Complex>& X) {
    size_t n = X.size();
    std::vector<Complex> x(n);

    for (size_t j = 0; j < n; ++j) {
        Complex sum(0.0, 0.0);
        for (size_t k = 0; k < n; ++k) {
            // W transformacie odwrotnej znak w wykładniku jest dodatni
            double angle = 2.0 * PI * k * j / n;
            sum += X[k] * std::polar(1.0, angle);
        }
        // Normalizacja przez podzielenie przez długość ciągu
        x[j] = sum / static_cast<double>(n);
    }

    return x;
}

// Splot liniowy dwóch ciągów za pomocą DFT i IDFT
std::vector<Complex> convolution(std::vector<Complex> a, std::vector<Complex> b) {
    if (a.empty() || b.empty()) return {};

    // Długość wyniku splotu liniowego to |a| + |b| - 1
    size_t result_size = a.size() + b.size() - 1;

    // Dopełnienie zerami (zero-padding), aby uniknąć splotu cyklicznego
    a.resize(result_size, Complex(0.0, 0.0));
    b.resize(result_size, Complex(0.0, 0.0));

    // Transformata obu sygnałów
    std::vector<Complex> A = dft(a);
    std::vector<Complex> B = dft(b);

    // Mnożenie punktowe w dziedzinie częstotliwości
    std::vector<Complex> C(result_size);
    for (size_t k = 0; k < result_size; ++k) {
        C[k] = A[k] * B[k];
    }

    // Powrót do dziedziny czasu
    return idft(C);
}

int main() {
    // Przykładowe ciągi (odpowiadają wielomianom: 1 + 2x + 3x^2 oraz 4 + 5x)
    std::vector<Complex> a = {1.0, 2.0, 3.0};
    std::vector<Complex> b = {4.0, 5.0};

    std::vector<Complex> conv = convolution(a, b);

    std::cout << std::fixed << std::setprecision(4);
    std::cout << "Splot (a * b):\n";
    for (size_t i = 0; i < conv.size(); ++i) {
        // Dla danych rzeczywistych część urojona jest bliska 0
        std::cout << "c[" << i << "] = " << conv[i].real() << "\n";
    }

    return 0;
}