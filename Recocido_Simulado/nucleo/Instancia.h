#pragma once

#include <string>
#include <vector>

#include "nucleo/Configuracion.h"
#include "nucleo/Especie.h"
#include "nucleo/Fertilizante.h"
#include "nucleo/Matriz.h"

namespace nucleo {

class Instancia {
public:
    struct Aporte {
        int especie;
        double alfa;
    };

    Instancia(std::string nombre, std::vector<Especie> especies, std::vector<Fertilizante> fertilizantes,
              int etapas, Matriz Cmin, Matriz Cmax, std::vector<double> C0, double V, double Emax, int k,
              double gamma, double Kref);

    const std::string& nombre() const { return nombre_; }
    int numEspecies() const { return static_cast<int>(especies_.size()); }
    int numFertilizantes() const { return static_cast<int>(fertilizantes_.size()); }
    int numEtapas() const { return etapas_; }
    int dimension() const { return numFertilizantes() * numEtapas(); }

    const Especie& especie(int e) const { return especies_[static_cast<std::size_t>(e)]; }
    const Fertilizante& fertilizante(int f) const { return fertilizantes_[static_cast<std::size_t>(f)]; }
    int indiceEspecie(const std::string& simbolo) const;
    int indiceFertilizante(const std::string& nombre) const;

    double V() const { return V_; }
    double Emax() const { return Emax_; }
    int k() const { return k_; }
    double gamma() const { return gamma_; }
    double Kref() const { return Kref_; }
    void fijarGamma(double gamma) { gamma_ = gamma; }

    double Cmin(int e, int s) const { return Cmin_(e, s); }
    double Cmax(int e, int s) const { return Cmax_(e, s); }
    double Cref(int e, int s) const { return Cref_(e, s); }
    double C0(int e) const { return C0_[static_cast<std::size_t>(e)]; }

    double alfa(int e, int f) const { return alfa_(e, f); }
    const std::vector<Aporte>& aportes(int f) const { return aportes_[static_cast<std::size_t>(f)]; }
    int posicionesNoNulas() const { return posicionesNoNulas_; }

    double L() const { return L_; }
    double cationesAgua() const { return u_; }
    double coeficienteCationes(int f) const { return coefCationes_[static_cast<std::size_t>(f)]; }
    double desviacionNula() const { return D0_; }
    double beta(int f, int s) const { return beta_(f, s); }
    const Matriz& cotasBusqueda() const { return beta_; }

    void validar(const Configuracion& configuracion) const;

private:
    void calcularDerivados();

    std::string nombre_;
    std::vector<Especie> especies_;
    std::vector<Fertilizante> fertilizantes_;
    int etapas_;
    Matriz Cmin_, Cmax_, Cref_;
    std::vector<double> C0_;
    double V_, Emax_;
    int k_;
    double gamma_, Kref_;

    Matriz alfa_;
    std::vector<std::vector<Aporte>> aportes_;
    int posicionesNoNulas_ = 0;
    double L_ = 0.0, u_ = 0.0, D0_ = 0.0;
    std::vector<double> coefCationes_;
    Matriz beta_;
};

}  // namespace nucleo
