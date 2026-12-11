#include "ModuloEjecucion.h"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <stdexcept>

ConfiguracionEjecucion ModuloEjecucion::leerConfiguracion(const std::string& ruta) {
    const auto p = leerClaveValor(ruta);
    auto valor = [&p](const std::string& clave) {
        const auto it = p.find(clave);
        if (it == p.end()) throw std::runtime_error("parametros_ssa.csv: falta la clave '" + clave + "'");
        return it->second;
    };
    ConfiguracionEjecucion c;
    c.parametros.poblacion = aEntero(valor("poblacion"), "poblacion");
    c.parametros.ra = aReal(valor("ra"), "ra");
    c.parametros.pc = aReal(valor("pc"), "pc");
    c.parametros.pm = aReal(valor("pm"), "pm");
    c.parametros.iteraciones = aEntero(valor("iteraciones"), "iteraciones");
    c.repeticiones = aEntero(valor("repeticiones"), "repeticiones");
    if (c.parametros.poblacion < 1 || c.parametros.iteraciones < 1 || c.repeticiones < 1)
        throw std::runtime_error("parametros_ssa.csv: poblacion, iteraciones y repeticiones deben ser positivos");
    return c;
}

std::uint64_t ModuloEjecucion::semilla(const Instancia& instancia, int repeticion) {
    const std::string caso = instancia.nombre + "/aranas/gamma=" + std::to_string(instancia.gamma);
    return derivarSemilla(caso, static_cast<std::uint64_t>(repeticion));
}

std::vector<ResultadoSSA> ModuloEjecucion::ejecutar(const Instancia& I, const ConfiguracionEjecucion& c,
                                                    const std::string& rutaSalida, std::FILE* pantalla) {
    std::ofstream salida(rutaSalida);
    if (!salida) throw std::runtime_error("No se pudo crear " + rutaSalida);
    salida << std::setprecision(17);
    salida << "repeticion,semilla,Z,D,K,costo,seleccionados,iteraciones,evaluaciones\n";

    const ParametrosSSA& P = c.parametros;
    if (pantalla) {
        std::fprintf(pantalla,
                     "%s: %d fertilizantes x %d etapas, gamma = %.2f; poblacion %d, ra %.3g, pc %.3g, pm %.3g; "
                     "%d ejecuciones\n",
                     I.nombre.c_str(), I.F, I.S, I.gamma, P.poblacion, P.ra, P.pc, P.pm, c.repeticiones);
        std::fprintf(pantalla, "%4s %12s %10s %10s %10s %4s %8s %10s\n", "rep", "Z mejor", "D", "costo", "K", "y",
                     "iter", "evals");
    }

    const AlgoritmoSSA algoritmo(I, P);
    std::vector<ResultadoSSA> resultados;
    for (int rep = 1; rep <= c.repeticiones; ++rep) {
        Aleatorio azar(semilla(I, rep));
        resultados.push_back(algoritmo.ejecutar(azar));
        const ResultadoSSA& r = resultados.back();
        const Solucion& x = r.mejor;
        const int y = x.numSeleccionados();
        if (pantalla)
            std::fprintf(pantalla, "%4d %12.6f %10.4f %10.4f %10.4f %4d %8d %10ld\n", rep, x.Z, x.D, x.costo, x.K, y,
                         r.iteraciones, r.evaluaciones);
        salida << rep << ',' << r.semilla << ',' << x.Z << ',' << x.D << ',' << x.K << ',' << x.costo << ',' << y
               << ',' << r.iteraciones << ',' << r.evaluaciones << '\n';
    }
    return resultados;
}

void ModuloEjecucion::escribirFormulacion(const Instancia& I, const std::vector<ResultadoSSA>& resultados,
                                          const std::string& rutaFormulacion, std::FILE* pantalla) {
    std::ofstream salida(rutaFormulacion);
    if (!salida) throw std::runtime_error("No se pudo crear " + rutaFormulacion);
    salida << std::setprecision(17);
    salida << "repeticion,fertilizante,etapa,dosis_g\n";
    for (std::size_t i = 0; i < resultados.size(); ++i) {
        const Solucion& x = resultados[i].mejor;
        for (int f = 0; f < I.F; ++f)
            for (int s = 0; s < I.S; ++s)
                if (x.dosis(f, s) > 0.0)
                    salida << i + 1 << ',' << I.fertilizantes[f].nombre << ',' << s + 1 << ',' << x.dosis(f, s) << '\n';
    }

    if (!pantalla || resultados.empty()) return;
    std::size_t mejor = 0;
    for (std::size_t i = 1; i < resultados.size(); ++i)
        if (resultados[i].mejor.Z < resultados[mejor].mejor.Z) mejor = i;
    const Solucion& x = resultados[mejor].mejor;
    int ancho = 12;
    for (int f = 0; f < I.F; ++f)
        if (x.seleccionado(f)) ancho = std::max(ancho, static_cast<int>(I.fertilizantes[f].nombre.size()));

    std::fprintf(pantalla, "\nMejor formulacion: repeticion %zu, Z = %.6f, D = %.4f, costo = %.4f USD, %d fertilizantes\n",
                 mejor + 1, x.Z, x.D, x.costo, x.numSeleccionados());
    std::fprintf(pantalla, "Dosis en gramos para el tanque de %.0f L\n", I.V);
    std::fprintf(pantalla, "%-*s", ancho, "fertilizante");
    for (int s = 0; s < I.S; ++s) std::fprintf(pantalla, "     etapa %d", s + 1);
    std::fprintf(pantalla, "\n");
    for (int f = 0; f < I.F; ++f) {
        if (!x.seleccionado(f)) continue;
        std::fprintf(pantalla, "%-*s", ancho, I.fertilizantes[f].nombre.c_str());
        for (int s = 0; s < I.S; ++s) {
            if (x.dosis(f, s) > 0.0)
                std::fprintf(pantalla, " %11.2f", x.dosis(f, s));
            else
                std::fprintf(pantalla, " %11s", "-");
        }
        std::fprintf(pantalla, "\n");
    }
    std::fprintf(pantalla, "Formulacion de cada repeticion en %s\n", rutaFormulacion.c_str());
}
