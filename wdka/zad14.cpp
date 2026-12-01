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

int main() {
    // Przykładowy sygnał wejściowy (może składać się z liczb rzeczywistych lub zespolonych)
    std::vector<Complex> signal = {1.0, 2.0, 3.0, 4.0};

    // Obliczenie DFT
    std::vector<Complex> spectrum = dft(signal);

    std::cout << std::fixed << std::setprecision(4);
    std::cout << "Wynik DFT:\n";
    for (size_t k = 0; k < spectrum.size(); ++k) {
        std::cout << "X[" << k << "] = " << spectrum[k] << "\n";
    }

    // Powrót do dziedziny czasu (IDFT) w celu weryfikacji
    std::vector<Complex> reconstructed = idft(spectrum);

    std::cout << "\nOdtworzony sygnal (IDFT):\n";
    for (size_t j = 0; j < reconstructed.size(); ++j) {
        // Bierzemy część rzeczywistą (część urojona powinna być bliska 0)
        std::cout << "x[" << j << "] = " << reconstructed[j].real() << "\n";
    }

    return 0;
}