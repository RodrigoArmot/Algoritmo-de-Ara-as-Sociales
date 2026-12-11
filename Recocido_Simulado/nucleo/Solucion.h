#pragma once

#include <cstddef>
#include <vector>

#include "nucleo/Instancia.h"
#include "nucleo/Matriz.h"

namespace nucleo {

class Solucion {
public:
    Solucion() = default;
    explicit Solucion(const Instancia& instancia);

    Matriz q;
    std::vector<unsigned char> z;
    std::vector<unsigned char> y;

    Matriz C;
    Matriz sigmaDefecto;
    Matriz sigmaExceso;
    double costo = 0.0;
    double D = 0.0;
    double K = 0.0;
    double Z = 0.0;
    bool evaluada = false;

    int numFertilizantes() const { return q.filas(); }
    int numEtapas() const { return q.columnas(); }
    bool empleado(int f, int s) const { return z[indice(f, s)] != 0; }
    bool seleccionado(int f) const { return y[static_cast<std::size_t>(f)] != 0; }
    int numSeleccionados() const;

    void derivarBinarias();

private:
    std::size_t indice(int f, int s) const {
        return static_cast<std::size_t>(f) *
            static_cast<std::size_t>(numEtapas()) +
                static_cast<std::size_t>(s);
    }
};

}
