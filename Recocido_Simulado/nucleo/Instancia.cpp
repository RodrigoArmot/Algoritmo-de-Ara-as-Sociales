#include "nucleo/Instancia.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

#include "nucleo/Desviacion.h"

namespace nucleo {

Instancia::Instancia(std::string nombre, std::vector<Especie> especies, std::vector<Fertilizante> fertilizantes,
                     int etapas, Matriz Cmin, Matriz Cmax, std::vector<double> C0, double V, double Emax, int k,
                     double gamma, double Kref)
    : nombre_(std::move(nombre)),
      especies_(std::move(especies)),
      fertilizantes_(std::move(fertilizantes)),
      etapas_(etapas),
      Cmin_(std::move(Cmin)),
      Cmax_(std::move(Cmax)),
      C0_(std::move(C0)),
      V_(V),
      Emax_(Emax),
      k_(k),
      gamma_(gamma),
      Kref_(Kref) {
    const int E = numEspecies();
    if (E == 0 || numFertilizantes() == 0 || etapas_ < 1)
        throw std::invalid_argument(nombre_ + ": la instancia necesita especies, fertilizantes y etapas");
    if (Cmin_.filas() != E || Cmin_.columnas() != etapas_ || Cmax_.filas() != E || Cmax_.columnas() != etapas_)
        throw std::invalid_argument(nombre_ + ": los límites deben ser |E| × |S|");
    if (static_cast<int>(C0_.size()) != E)
        throw std::invalid_argument(nombre_ + ": el agua de partida debe tener |E| posiciones");
    for (const auto& f : fertilizantes_)
        if (static_cast<int>(f.n.size()) != E)
            throw std::invalid_argument(nombre_ + ": la fórmula de " + f.nombre + " no tiene |E| posiciones");
    if (!(V_ > 0.0)) throw std::invalid_argument(nombre_ + ": el volumen debe ser positivo");
    for (const auto& f : fertilizantes_)
        if (!(f.mw > 0.0)) throw std::invalid_argument(nombre_ + ": peso molecular no positivo en " + f.nombre);
    calcularDerivados();
}

void Instancia::calcularDerivados() {
    const int E = numEspecies(), F = numFertilizantes(), S = numEtapas();

    alfa_ = Matriz(E, F);
    aportes_.assign(static_cast<std::size_t>(F), {});
    posicionesNoNulas_ = 0;
    for (int f = 0; f < F; ++f) {
        const Fertilizante& fert = fertilizante(f);
        for (int e = 0; e < E; ++e) {
            const int n = fert.n[static_cast<std::size_t>(e)];
            if (n == 0) continue;
            const double a = 1000.0 * especie(e).pesoAtomico * n / (fert.mw * V_);
            alfa_(e, f) = a;
            aportes_[static_cast<std::size_t>(f)].push_back({e, a});
            ++posicionesNoNulas_;
        }
    }

    Cref_ = Matriz(E, S);
    for (int e = 0; e < E; ++e)
        for (int s = 0; s < S; ++s)
            Cref_(e, s) = Cmin_(e, s) > 0.0 ? (Cmin_(e, s) + Cmax_(e, s)) / 2.0 : Cmax_(e, s) / 2.0;

    L_ = 9.819 * Emax_ - 1.462;

    u_ = 0.0;
    for (int e = 0; e < E; ++e)
        if (especie(e).enEmas()) u_ += C0(e) / especie(e).pesoEquivalente();

    coefCationes_.assign(static_cast<std::size_t>(F), 0.0);
    for (int f = 0; f < F; ++f)
        for (const auto& a : aportes(f))
            if (especie(a.especie).enEmas())
                coefCationes_[static_cast<std::size_t>(f)] += a.alfa / especie(a.especie).pesoEquivalente();

    D0_ = 0.0;
    for (int s = 0; s < S; ++s)
        for (int e = 0; e < E; ++e)
            D0_ += (holguraDefecto(C0(e), Cmin_(e, s)) + holguraExceso(C0(e), Cmax_(e, s))) / Cref_(e, s);

    beta_ = Matriz(F, S, std::numeric_limits<double>::infinity());
    for (int f = 0; f < F; ++f)
        for (int s = 0; s < S; ++s)
            for (const auto& a : aportes(f)) {
                const double cota = (Cmax_(a.especie, s) + D0_ * Cref_(a.especie, s)) / a.alfa;
                beta_(f, s) = std::min(beta_(f, s), cota);
            }
}

int Instancia::indiceEspecie(const std::string& simbolo) const {
    for (int e = 0; e < numEspecies(); ++e)
        if (especie(e).simbolo == simbolo) return e;
    return -1;
}

int Instancia::indiceFertilizante(const std::string& nombre) const {
    for (int f = 0; f < numFertilizantes(); ++f)
        if (fertilizante(f).nombre == nombre) return f;
    return -1;
}

void Instancia::validar(const Configuracion& configuracion) const {
    auto fallar = [this](const std::string& motivo) { throw std::invalid_argument(nombre_ + ": " + motivo); };

    for (int e = 0; e < numEspecies(); ++e)
        for (int s = 0; s < numEtapas(); ++s) {
            if (Cmin_(e, s) > Cmax_(e, s)) fallar("Cmin > Cmax en " + especie(e).simbolo);
            if (!(Cref_(e, s) > 0.0)) fallar("la concentración de referencia de " + especie(e).simbolo + " no es positiva");
        }
    for (const auto& f : fertilizantes_)
        if (f.P < 0.0) fallar("precio negativo en " + f.nombre);
    if (!(gamma_ > 0.0 && gamma_ <= 1.0)) fallar("γ debe cumplir 0 < γ ≤ 1");

    if (configuracion.dosisMinima)
        for (const auto& f : fertilizantes_)
            if (f.epsilon < 0.0 || !(f.delta > 0.0) || f.epsilon > f.delta)
                fallar("se necesita 0 ≤ ε ≤ δ y δ > 0 en " + f.nombre);
    if (configuracion.conductividad) {
        bool hayCationes = false;
        for (const auto& e : especies_) hayCationes = hayCationes || e.enEmas();
        if (!hayCationes) fallar("la conductividad necesita especies en E+");
        if (!(u_ < L_)) fallar("el agua de partida agota el límite de conductividad: instancia descartada");
    }
    if (configuracion.cardinalidad && k_ < 1) fallar("k debe ser al menos 1");
    if (configuracion.normalizarCosto && !(Kref_ > 0.0)) fallar("el costo de referencia debe ser positivo");
}

}  // namespace nucleo
