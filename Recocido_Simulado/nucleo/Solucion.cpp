#include "nucleo/Solucion.h"

namespace nucleo {

Solucion::Solucion(const Instancia& instancia)
    : q(instancia.numFertilizantes(), instancia.numEtapas()),
      z(static_cast<std::size_t>(instancia.dimension()), 0),
      y(static_cast<std::size_t>(instancia.numFertilizantes()), 0),
      C(instancia.numEspecies(), instancia.numEtapas()),
      sigmaDefecto(instancia.numEspecies(), instancia.numEtapas()),
      sigmaExceso(instancia.numEspecies(), instancia.numEtapas()) {}

int Solucion::numSeleccionados() const {
    int n = 0;
    for (unsigned char v : y) n += v != 0;
    return n;
}

void Solucion::derivarBinarias() {
    const int F = numFertilizantes(), S = numEtapas();
    z.assign(static_cast<std::size_t>(F) * static_cast<std::size_t>(S), 0);
    y.assign(static_cast<std::size_t>(F), 0);
    for (int f = 0; f < F; ++f)
        for (int s = 0; s < S; ++s)
            if (q(f, s) > 0.0) {
                z[indice(f, s)] = 1;
                y[static_cast<std::size_t>(f)] = 1;
            }
}

}  // namespace nucleo
