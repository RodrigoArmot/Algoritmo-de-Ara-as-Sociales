#include "nucleo/OperadorReparacion.h"

#include <limits>

namespace nucleo {

InformeReparacion OperadorReparacion::reparar(Solucion& x) const {
    const Instancia& I = *instancia_;
    const int F = I.numFertilizantes(), S = I.numEtapas();
    const double nan = std::numeric_limits<double>::quiet_NaN();

    InformeReparacion informe;
    informe.cationesAntes.assign(static_cast<std::size_t>(S), nan);
    informe.lambda.assign(static_cast<std::size_t>(S), 1.0);
    informe.aporteRelativo.assign(static_cast<std::size_t>(F), nan);

    if (configuracion_.dosisMinima) {
        for (int f = 0; f < F; ++f) {
            const double eps = I.fertilizante(f).epsilon, delta = I.fertilizante(f).delta;
            for (int s = 0; s < S; ++s) {
                double& q = x.q(f, s);
                if (q > delta) q = delta;
                if (q > 0.0 && q < eps) q = q < eps / 2.0 ? 0.0 : eps;
            }
        }
    }

    if (configuracion_.conductividad) {
        const double u = I.cationesAgua(), L = I.L();
        for (int s = 0; s < S; ++s) {
            double v = 0.0;
            for (int f = 0; f < F; ++f) v += I.coeficienteCationes(f) * x.q(f, s);
            informe.cationesAntes[static_cast<std::size_t>(s)] = u + v;
            if (u + v <= L) continue;
            const double lambda = (L - u) / v;
            informe.lambda[static_cast<std::size_t>(s)] = lambda;
            for (int f = 0; f < F; ++f) {
                double& q = x.q(f, s);
                q *= lambda;
                if (configuracion_.dosisMinima && q > 0.0 && q < I.fertilizante(f).epsilon) q = 0.0;
            }
        }
    }

    x.derivarBinarias();

    if (configuracion_.cardinalidad) {
        int adquiridos = 0;
        for (int f = 0; f < F; ++f)
            if (x.seleccionado(f)) {
                informe.aporteRelativo[static_cast<std::size_t>(f)] = aporteRelativo(x, f);
                ++adquiridos;
            }
        while (adquiridos > I.k()) {
            int retirar = -1;
            for (int f = 0; f < F; ++f) {
                if (!x.seleccionado(f)) continue;
                if (retirar == -1) {
                    retirar = f;
                    continue;
                }
                const double Af = informe.aporteRelativo[static_cast<std::size_t>(f)];
                const double Ar = informe.aporteRelativo[static_cast<std::size_t>(retirar)];
                const double Pf = I.fertilizante(f).P, Pr = I.fertilizante(retirar).P;
                if (Af < Ar || (Af == Ar && (Pf > Pr || (Pf == Pr && f > retirar)))) retirar = f;
            }
            for (int s = 0; s < S; ++s) x.q(retirar, s) = 0.0;
            x.derivarBinarias();
            informe.retirados.push_back(retirar);
            --adquiridos;
        }
    }

    x.evaluada = false;
    return informe;
}

double OperadorReparacion::sumaCationes(const Solucion& x, int etapa) const {
    const Instancia& I = *instancia_;
    double v = 0.0;
    for (int f = 0; f < I.numFertilizantes(); ++f) v += I.coeficienteCationes(f) * x.q(f, etapa);
    return I.cationesAgua() + v;
}

double OperadorReparacion::aporteRelativo(const Solucion& x, int f) const {
    const Instancia& I = *instancia_;
    double A = 0.0;
    for (int s = 0; s < I.numEtapas(); ++s)
        for (const auto& a : I.aportes(f))
            if (I.Cmin(a.especie, s) > 0.0) A += a.alfa * x.q(f, s) / I.Cref(a.especie, s);
    return A;
}

}
