#include <iostream>
#include <string>
#include <functional>
#include "writer.hpp"

// Jeśli na wejściu podamy (x, r), (y, s) oraz f: (int, int) -> WriterInt,
// obliczamy (z, t) = f(x, y) i zwracamy (z, r + s + t).
WriterInt liftA2(const WriterInt& wx, const WriterInt& wy, const std::function<WriterInt(int, int)>& f) {
    WriterInt wz = f(wx.value, wy.value);
    return {wz.value, wx.log + wy.log + wz.log};
}

// Funkcja licząca krok reszty z dzieleniem wraz z logowaniem
WriterInt mod_step(int a, int b) {
    int r = a % b;
    std::string entry = "gcd(" + std::to_string(a) + ", " + std::to_string(b) + ") -> reszta: " 
                      + std::to_string(a) + " mod " + std::to_string(b) + " = " + std::to_string(r) + "\n";
    return {r, entry};
}

// Rekurencyjny algorytm Euklidesa wykorzystujący liftA2
WriterInt gcd_writer(WriterInt a, WriterInt b) {
    if (b.value == 0) {
        // Warunek stopu: dopisujemy informację o wyniku za pomocą bind i tell
        return bind(a, [](int res) {
            return WriterInt{res, "Koniec: NWD = " + std::to_string(res) + "\n"};
        });
    }
    
    // Obliczamy nową resztę (a % b) wraz z jej historią za pomocą liftA2
    WriterInt remainder = liftA2(a, b, mod_step);
    
    // Przekazujemy b (bez jego starego logu, bo b ma już ten log lub jest nowym argumentem)
    // Uwaga: aby uniknąć duplikowania logu 'b' w kolejnych krokach rekurencji,
    // b przekazujemy z wyczyszczonym logiem, ponieważ jego historia została już wchłonięta do 'remainder'.
    return gcd_writer(unit(b.value), remainder);
}

int main() {
    // --- Test Zadania 16 ---
    std::cout << "=== ZADANIE 16: Algorytm Euklidesa (GCD) z liftA2 ===\n";
    WriterInt a = {48, "Inicjalizacja a = 48\n"};
    WriterInt b = {18, "Inicjalizacja b = 18\n"};

    WriterInt gcd_res = gcd_writer(a, b);
    std::cout << "Wynik GCD: " << gcd_res.value << "\n";
    std::cout << "Slad obliczen:\n" << gcd_res.log;

    return 0;
}