#include "nucleo/FuncionObjetivo.h"

#include "nucleo/Desviacion.h"

namespace nucleo {

void FuncionObjetivo::evaluar(Solucion& x) const {
    const Instancia& I = *instancia_;
    const int E = I.numEspecies(), F = I.numFertilizantes(), S = I.numEtapas();

    double D = 0.0;
    for (int s = 0; s < S; ++s) {
        for (int e = 0; e < E; ++e) x.C(e, s) = I.C0(e);
        for (int f = 0; f < F; ++f) {
            const double q = x.q(f, s);
            if (q == 0.0) continue;
            for (const auto& a : I.aportes(f)) {
                x.C(a.especie, s) += a.alfa * q;
            }
        }
        for (int e = 0; e < E; ++e) {
            x.sigmaDefecto(e, s) = holguraDefecto(x.C(e, s), I.Cmin(e, s));
            x.sigmaExceso(e, s) = holguraExceso(x.C(e, s), I.Cmax(e, s));
            D += (x.sigmaDefecto(e, s) + x.sigmaExceso(e, s)) / I.Cref(e, s);
        }
    }

    double costo = 0.0;
    for (int s = 0; s < S; ++s)
        for (int f = 0; f < F; ++f) {
            costo += x.q(f, s) / 1000.0 * I.fertilizante(f).P;
        }
    x.D = D;
    x.costo = costo;
    x.K = configuracion_.normalizarCosto ? costo / I.Kref() : costo;
    x.Z = combinar(I.gamma(), x.D, x.K);
    x.evaluada = true;
    ++evaluaciones_;
}

}
