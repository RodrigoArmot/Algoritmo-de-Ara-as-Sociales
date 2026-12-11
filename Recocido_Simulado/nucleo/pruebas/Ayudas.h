#pragma once

#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "nucleo/Aleatorio.h"
#include "nucleo/CargadorInstancia.h"
#include "nucleo/Csv.h"
#include "nucleo/OperadorReparacion.h"
#include "nucleo/Rutas.h"
#include "nucleo/Solucion.h"

namespace pruebas {

inline nucleo::ProblemaCargado cargar(const std::string& instancia) {
    return nucleo::CargadorInstancia::cargar(nucleo::rutaInstancia(instancia));
}

inline nucleo::Solucion posicionAnexoG(const nucleo::Instancia& I, const std::string& momento, int arana) {
    const auto tabla = nucleo::csv::leer(nucleo::rutaDatos() / "oraculo" / "anexo_g_posiciones.csv");
    const auto cM = static_cast<std::size_t>(tabla.columna("momento"));
    const auto cA = static_cast<std::size_t>(tabla.columna("arana"));
    const auto cF = static_cast<std::size_t>(tabla.columna("fertilizante"));
    const auto cS = static_cast<std::size_t>(tabla.columna("etapa"));
    const auto cQ = static_cast<std::size_t>(tabla.columna("q"));
    nucleo::Solucion x(I);
    int leidas = 0;
    for (const auto& fila : tabla.filas) {
        if (fila[cM] != momento || nucleo::csv::aEntero(fila[cA], "arana") != arana) continue;
        const int f = I.indiceFertilizante(fila[cF]);
        if (f < 0) throw std::runtime_error("Fertilizante del Anexo G ausente de la instancia: " + fila[cF]);
        x.q(f, nucleo::csv::aEntero(fila[cS], "etapa") - 1) = nucleo::csv::aReal(fila[cQ], "q");
        ++leidas;
    }
    if (leidas != I.dimension()) throw std::runtime_error("Posición del Anexo G incompleta: " + momento);
    x.derivarBinarias();
    return x;
}

class SecuenciaFija : public nucleo::Aleatorio {
public:
    explicit SecuenciaFija(std::vector<double> valores) : Aleatorio(0), valores_(std::move(valores)) {}
    using Aleatorio::uniforme;
    double uniforme() override { return valores_[i_++ % valores_.size()]; }
    std::size_t consumidos() const { return i_; }

private:
    std::vector<double> valores_;
    std::size_t i_ = 0;
};

inline double cercaRelativa(double esperado) { return 1e-9 * std::max(1.0, std::fabs(esperado)); }

inline void esperarAdmisible(const nucleo::Instancia& I, const nucleo::Configuracion& c, const nucleo::Solucion& x) {
    const nucleo::OperadorReparacion rep(I, c);
    for (int f = 0; f < I.numFertilizantes(); ++f)
        for (int s = 0; s < I.numEtapas(); ++s) {
            const double q = x.q(f, s);
            EXPECT_GE(q, 0.0);
            if (c.dosisMinima) {
                EXPECT_FALSE(q > 0.0 && q < I.fertilizante(f).epsilon) << "dosis en (0, ε)";
                EXPECT_LE(q, I.fertilizante(f).delta);
            }
            EXPECT_EQ(x.empleado(f, s), q > 0.0);
        }
    if (c.conductividad) {
        for (int s = 0; s < I.numEtapas(); ++s) EXPECT_LE(rep.sumaCationes(x, s), I.L() * (1.0 + 1e-12));
    }
    if (c.cardinalidad) {
        EXPECT_LE(x.numSeleccionados(), I.k());
    }
    for (int f = 0; f < I.numFertilizantes(); ++f) {
        bool alguna = false;
        for (int s = 0; s < I.numEtapas(); ++s) alguna = alguna || x.empleado(f, s);
        EXPECT_EQ(x.seleccionado(f), alguna);
    }
}

}  // namespace pruebas
