#include "nucleo/PosicionInicial.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace nucleo {

Solucion posicionInicial(const Instancia& I, const Configuracion& configuracion, Aleatorio& azar) {
    const int F = I.numFertilizantes();
    const int elegidos = configuracion.cardinalidad ? std::min(I.k(), F) : F;
    Solucion x(I);
    for (int f : azar.muestra(F, elegidos)) {
        const double eps = I.fertilizante(f).epsilon;
        for (int s = 0; s < I.numEtapas(); ++s) {
            const double beta = I.beta(f, s);
            if (!std::isfinite(beta))
                throw std::invalid_argument(I.nombre() + ": " + I.fertilizante(f).nombre +
                                            " no aporta ninguna especie y no tiene cota de búsqueda");
            x.q(f, s) = azar.uniforme(eps, beta);
        }
    }
    x.derivarBinarias();
    return x;
}

}
