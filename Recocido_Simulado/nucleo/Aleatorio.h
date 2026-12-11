#pragma once

#include <cstdint>
#include <random>
#include <vector>

namespace nucleo {

class Aleatorio {
public:
    explicit Aleatorio(std::uint64_t semilla) : motor_(semilla), semilla_(semilla) {}
    virtual ~Aleatorio() = default;

    virtual double uniforme() { return static_cast<double>(motor_() >> 11) * 0x1.0p-53; }
    double uniforme(double a, double b) { return a + (b - a) * uniforme(); }
    int entero(int n);
    std::vector<int> muestra(int n, int k);

    std::uint64_t semilla() const { return semilla_; }

private:
    std::mt19937_64 motor_;
    std::uint64_t semilla_;
};

}  // namespace nucleo
