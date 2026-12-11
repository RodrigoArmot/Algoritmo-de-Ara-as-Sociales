#pragma once

#include <algorithm>
#include <cstddef>
#include <vector>

namespace nucleo {

class Matriz {
public:
    Matriz() = default;
    Matriz(int filas, int columnas, double valor = 0.0)
        : filas_(filas),
          columnas_(columnas),
          datos_(static_cast<std::size_t>(filas) * static_cast<std::size_t>(columnas), valor) {}

    double& operator()(int i, int j) { return datos_[indice(i, j)]; }
    double operator()(int i, int j) const { return datos_[indice(i, j)]; }

    int filas() const { return filas_; }
    int columnas() const { return columnas_; }
    std::vector<double>& datos() { return datos_; }
    const std::vector<double>& datos() const { return datos_; }
    void llenar(double valor) { std::fill(datos_.begin(), datos_.end(), valor); }

    bool operator==(const Matriz& otra) const {
        return filas_ == otra.filas_ && columnas_ == otra.columnas_ && datos_ == otra.datos_;
    }
    bool operator!=(const Matriz& otra) const { return !(*this == otra); }

private:
    std::size_t indice(int i, int j) const {
        return static_cast<std::size_t>(i) * static_cast<std::size_t>(columnas_) +
               static_cast<std::size_t>(j);
    }

    int filas_ = 0;
    int columnas_ = 0;
    std::vector<double> datos_;
};

}  // namespace nucleo
