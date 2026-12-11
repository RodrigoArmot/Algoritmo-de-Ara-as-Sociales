#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

#include "nucleo/Ejecutor.h"
#include "nucleo/Semilla.h"
#include "programa/Modos.h"
#include "programa/Opciones.h"
#include "recocido/RecocidoSimulado.h"

namespace programa {

namespace {

const char* const USO =
    "Uso: recocido_simulado recocido <instancia> [--repeticiones 10] [--hilos N] [--gamma g]\n"
    "         [--arranque gi|poblacion] [--p 0.8] [--I 1000] [--n 100] [--salida archivo.csv]\n"
    "         [--tf 1] [--Ev 0.15] [--vecino todos|uno] [--aceptacion metropolis|mejoras]\n"
    "         [--perturbacion decreciente|fija] [--delta pareja|media] [--activar]\n"
    "\n"
    "Sobre una instancia con restricciones, el arranque por omisión es el de la población inicial\n"
    "de las arañas; sin restricciones, el de Guerra Ibarra.\n";

}  // namespace

int modoRecocido(const Argumentos& args) {
    if (args.tiene("ayuda")) return mostrarUso(USO);
    if (args.posicionales().size() != 1) return errorDeUso(USO);
    const auto problema = cargarProblema(args);
    const nucleo::Instancia& instancia = problema.instancia;
    const recocido::ParametrosRecocido parametros = parametrosRecocido(args, problema.configuracion);
    const std::string arranque = nombreArranque(parametros.arranque);
    const int repeticiones = args.entero("repeticiones", 10);

    const recocido::RecocidoSimulado sa(instancia, problema.configuracion, parametros);
    const std::string caso = nucleo::semilla::caso(instancia.nombre(), "recocido", instancia.gamma());
    const auto resultados =
        nucleo::ejecutarEnParalelo<recocido::ResultadoRecocido>(repeticiones, args.hilos(), [&](int i) {
            nucleo::Aleatorio azar(nucleo::semilla::derivar(caso, static_cast<std::uint64_t>(i + 1)));
            return sa.ejecutar(azar);
        });

    std::printf("%s: %d fertilizantes x %d etapas, gamma = %.2f, arranque %s, %d ejecuciones\n",
                instancia.nombre().c_str(), instancia.numFertilizantes(), instancia.numEtapas(), instancia.gamma(),
                arranque.c_str(), repeticiones);
    std::printf("%4s %12s %12s %10s %10s %10s %4s\n", "rep", "Z final", "Z mejor", "D mejor", "costo", "K mejor", "y");
    std::ofstream salida;
    if (args.tiene("salida")) {
        salida = abrirSalida(args.texto("salida", ""));
        salida << std::setprecision(17);
        salida << "repeticion,semilla,Z_final,D_final,K_final,costo_final,Z_mejor,D_mejor,K_mejor,costo_mejor,"
                  "seleccionados_mejor,evaluaciones\n";
    }
    for (int i = 0; i < repeticiones; ++i) {
        const auto& r = resultados[static_cast<std::size_t>(i)];
        std::printf("%4d %12.6f %12.6f %10.4f %10.4f %10.4f %4d\n", i + 1, r.final.Z, r.mejor.Z, r.mejor.D,
                    r.mejor.costo, r.mejor.K, r.mejor.numSeleccionados());
        if (salida.is_open())
            salida << i + 1 << ',' << r.semilla << ',' << r.final.Z << ',' << r.final.D << ',' << r.final.K << ','
                   << r.final.costo << ',' << r.mejor.Z << ',' << r.mejor.D << ',' << r.mejor.K << ','
                   << r.mejor.costo << ',' << r.mejor.numSeleccionados() << ',' << r.evaluaciones << '\n';
    }
    return 0;
}

}  // namespace programa
