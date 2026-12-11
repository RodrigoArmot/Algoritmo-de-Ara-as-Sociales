#include <chrono>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>

#include "nucleo/CargadorInstancia.h"
#include "nucleo/Ejecutor.h"
#include "nucleo/Estadistica.h"
#include "nucleo/Rutas.h"
#include "nucleo/Semilla.h"
#include "programa/Modos.h"
#include "programa/Opciones.h"
#include "recocido/RecocidoSimulado.h"

namespace programa {

namespace {

struct Ejecucion {
    double gamma = 0.0;
    int repeticion = 0;
    std::uint64_t semilla = 0;
    double reFinal = 0.0, costoFinal = 0.0, aptitudFinal = 0.0;
    double reMejor = 0.0, costoMejor = 0.0, aptitudMejor = 0.0;
    double t0 = 0.0, alfa = 0.0;
    int temperaturas = 0;
    long evaluaciones = 0, aceptadas = 0, aceptadasPeores = 0;
};

std::map<std::string, std::vector<std::vector<std::string>>> leerTablaGI(const std::string& archivo) {
    const auto tabla = nucleo::csv::leer(nucleo::rutaDatos() / archivo);
    std::map<std::string, std::vector<std::vector<std::string>>> porGamma;
    for (const auto& fila : tabla.filas) porGamma[fila[0]].push_back(fila);
    return porGamma;
}

std::string clave(double gamma) {
    char texto[16];
    std::snprintf(texto, sizeof texto, "%.2f", gamma);
    std::string s(texto);
    while (s.back() == '0') s.pop_back();
    return s;
}

std::string num(double x, int decimales) {
    char texto[48];
    std::snprintf(texto, sizeof texto, "%.*f", decimales, x);
    return texto;
}

}  // namespace

int modoValidacion(const Argumentos& args) {
    const char* const uso =
        "Uso: recocido_simulado validacion [--repeticiones 10] [--hilos N] [--p 0.8] [--I 1000] [--n 100]\n"
        "         [--tf 1] [--Ev 0.15] [--vecino todos|uno] [--aceptacion metropolis|mejoras]\n"
        "         [--perturbacion decreciente|fija] [--delta pareja|media] [--activar]\n"
        "\n"
        "Recocido sobre el experimento 1 de Guerra Ibarra et al. (instancia gi_exp1), con cada γ de su\n"
        "Tabla 5. Escribe resultados/recocido/validacion_gi_exp1.csv y validacion_gi_exp1_resumen.csv.\n";
    if (args.tiene("ayuda")) return mostrarUso(uso);
    if (!args.posicionales().empty()) return errorDeUso(uso);
    const int repeticiones = args.entero("repeticiones", 10);
    const int hilos = args.hilos();
    const auto problema = nucleo::CargadorInstancia::cargar(nucleo::rutaInstancia("gi_exp1"));
    const recocido::ParametrosRecocido parametros = parametrosRecocido(args, problema.configuracion);
    const auto tabla5 = leerTablaGI("guerra_ibarra_tabla5.csv");
    const auto tabla6 = leerTablaGI("guerra_ibarra_tabla6.csv");

    std::printf("Recocido simulado, experimento 1 de Guerra Ibarra et al. (2026)\n");
    std::printf("%d fertilizantes, %d especies; p = %.2f, I = %d, n = %d, ll = %.0f, ul = %.0f, Ev = %.2f, "
                "tf = %g; %d ejecuciones por gamma, %d hilos\n\n",
                problema.instancia.numFertilizantes(), problema.instancia.numEspecies(), parametros.p, parametros.I,
                parametros.n, parametros.ll, parametros.ul, parametros.Ev, parametros.tf, repeticiones, hilos);

    const auto inicio = std::chrono::steady_clock::now();
    std::vector<Ejecucion> todas;
    for (double gamma : {0.65, 0.75, 0.85}) {
        nucleo::Instancia instancia = problema.instancia;
        instancia.fijarGamma(gamma);
        const recocido::RecocidoSimulado sa(instancia, problema.configuracion, parametros);
        const std::string caso = "gi_exp1/gamma=" + clave(gamma);
        const auto resultados = nucleo::ejecutarEnParalelo<Ejecucion>(repeticiones, hilos, [&](int i) {
            const std::uint64_t semilla = nucleo::semilla::derivar(caso, static_cast<std::uint64_t>(i + 1));
            nucleo::Aleatorio azar(semilla);
            const auto r = sa.ejecutar(azar);
            Ejecucion e;
            e.gamma = gamma;
            e.repeticion = i + 1;
            e.semilla = semilla;
            e.reFinal = r.final.D;
            e.costoFinal = r.final.costo;
            e.aptitudFinal = r.final.Z;
            e.reMejor = r.mejor.D;
            e.costoMejor = r.mejor.costo;
            e.aptitudMejor = r.mejor.Z;
            e.t0 = r.t0;
            e.alfa = r.alfa;
            e.temperaturas = r.temperaturas;
            e.evaluaciones = r.evaluaciones;
            e.aceptadas = r.aceptadas;
            e.aceptadasPeores = r.aceptadasPeores;
            return e;
        });
        todas.insert(todas.end(), resultados.begin(), resultados.end());
    }
    const double segundos = std::chrono::duration<double>(std::chrono::steady_clock::now() - inicio).count();

    const auto carpeta = nucleo::rutaProyecto() / "resultados" / "recocido";
    std::filesystem::create_directories(carpeta);
    {
        std::ofstream salida(carpeta / "validacion_gi_exp1.csv");
        salida << "gamma,repeticion,semilla,RE_final,costo_final,aptitud_final,RE_mejor,costo_mejor,"
                  "aptitud_mejor,t0,alfa,temperaturas,evaluaciones,aceptadas,aceptadas_peores\n";
        for (const auto& e : todas)
            salida << clave(e.gamma) << ',' << e.repeticion << ',' << e.semilla << ',' << num(e.reFinal, 10) << ','
                   << num(e.costoFinal, 10) << ',' << num(e.aptitudFinal, 10) << ',' << num(e.reMejor, 10) << ','
                   << num(e.costoMejor, 10) << ',' << num(e.aptitudMejor, 10) << ',' << num(e.t0, 10) << ','
                   << num(e.alfa, 12) << ',' << e.temperaturas << ',' << e.evaluaciones << ',' << e.aceptadas << ','
                   << e.aceptadasPeores << '\n';
    }

    std::ofstream resumen(carpeta / "validacion_gi_exp1_resumen.csv");
    resumen << "gamma,fuente,variable,n,minimo,maximo,media,desviacion\n";
    auto escribir = [&](const std::string& g, const std::string& fuente, const std::string& variable,
                        const nucleo::Resumen& r) {
        resumen << g << ',' << fuente << ',' << variable << ',' << r.n << ',' << num(r.minimo, 6) << ','
                << num(r.maximo, 6) << ',' << num(r.media, 6) << ',' << num(r.desviacion, 6) << '\n';
    };
    auto imprimir = [](const char* fuente, const nucleo::Resumen& re, const nucleo::Resumen& costo) {
        std::printf("  %-28s RE  %8.5f %8.5f %8.5f %8.5f   costo %7.2f %7.2f %7.3f %7.3f\n", fuente, re.minimo,
                    re.maximo, re.media, re.desviacion, costo.minimo, costo.maximo, costo.media, costo.desviacion);
    };

    std::printf("%-30s     %8s %8s %8s %8s   %13s %7s %7s %7s\n", "", "min", "max", "media", "desv", "min", "max",
                "media", "desv");
    for (double gamma : {0.65, 0.75, 0.85}) {
        const std::string g = clave(gamma);
        std::vector<double> reF, costoF, aptF, reM, costoM, aptM, reGI, costoGI, aptGI;
        for (const auto& e : todas) {
            if (clave(e.gamma) != g) continue;
            reF.push_back(e.reFinal);
            costoF.push_back(e.costoFinal);
            aptF.push_back(e.aptitudFinal);
            reM.push_back(e.reMejor);
            costoM.push_back(e.costoMejor);
            aptM.push_back(e.aptitudMejor);
        }
        for (const auto& fila : tabla5.at(g)) {
            reGI.push_back(nucleo::csv::aReal(fila[2], "RE"));
            costoGI.push_back(nucleo::csv::aReal(fila[3], "costo"));
            aptGI.push_back(nucleo::csv::aReal(fila[4], "aptitud"));
        }
        const auto rF = nucleo::resumir(reF), cF = nucleo::resumir(costoF), aF = nucleo::resumir(aptF);
        const auto rM = nucleo::resumir(reM), cM = nucleo::resumir(costoM), aM = nucleo::resumir(aptM);
        const auto rG = nucleo::resumir(reGI), cG = nucleo::resumir(costoGI), aG = nucleo::resumir(aptGI);
        escribir(g, "propia_final", "RE", rF);
        escribir(g, "propia_final", "costo", cF);
        escribir(g, "propia_final", "aptitud", aF);
        escribir(g, "propia_mejor", "RE", rM);
        escribir(g, "propia_mejor", "costo", cM);
        escribir(g, "propia_mejor", "aptitud", aM);
        escribir(g, "guerra_ibarra_tabla5", "RE", rG);
        escribir(g, "guerra_ibarra_tabla5", "costo", cG);
        escribir(g, "guerra_ibarra_tabla5", "aptitud", aG);
        for (const auto& fila : tabla6.at(g)) {
            const bool esMedia = fila[1] == "media";
            for (int c = 2; c <= 4; ++c) {
                const std::string variable = c == 2 ? "RE" : c == 3 ? "costo" : "aptitud";
                nucleo::Resumen r;
                r.n = 10;
                (esMedia ? r.media : r.desviacion) = nucleo::csv::aReal(fila[static_cast<std::size_t>(c)], variable);
                escribir(g, std::string("guerra_ibarra_tabla6_") + (esMedia ? "media" : "desviacion"), variable, r);
            }
        }
        std::printf("gamma = %s\n", g.c_str());
        imprimir("propia, solucion final", rF, cF);
        imprimir("propia, mejor encontrada", rM, cM);
        imprimir("Guerra Ibarra, Tabla 5", rG, cG);
    }
    std::printf("\n%zu ejecuciones en %.1f s. Resultados en resultados/recocido/validacion_gi_exp1*.csv\n",
                todas.size(), segundos);
    return 0;
}

}  // namespace programa
