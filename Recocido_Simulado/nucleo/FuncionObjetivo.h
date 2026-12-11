#pragma once

#include <cmath>

#include "nucleo/Configuracion.h"
#include "nucleo/Instancia.h"
#include "nucleo/Solucion.h"

namespace nucleo {

class FuncionObjetivo {
public:
    static constexpr double Zinf = -1.0;

    FuncionObjetivo(const Instancia& instancia, const Configuracion& configuracion)
        : instancia_(&instancia), configuracion_(configuracion) {}

    void evaluar(Solucion& solucion) const;

    long evaluaciones() const { return evaluaciones_; }

    static double combinar(double gamma, double D, double K) { return gamma * D + (1.0 - gamma) * K; }
    static double intensidad(double Z) { return std::log(1.0 / (Z - Zinf) + 1.0); }
    static double logIntensidad(double Z) { return std::log(intensidad(Z)); }

private:
    const Instancia* instancia_;
    Configuracion configuracion_;
    mutable long evaluaciones_ = 0;
};

}  // namespace nucleo
