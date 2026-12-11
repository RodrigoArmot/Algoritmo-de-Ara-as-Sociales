#include <cstdio>
#include <exception>

#include "Instancia.h"
#include "ModuloEjecucion.h"

int main(int argc, char* argv[]) {
    if (argc != 4 && argc != 5) {
        std::fputs("Uso: ssa_basico <carpeta de la instancia> <parametros_ssa.csv> <salida.csv> [formulacion.csv]\n",
                   stderr);
        return 2;
    }
    try {
        const Instancia instancia = Instancia::leer(argv[1]);
        const ConfiguracionEjecucion configuracion = ModuloEjecucion::leerConfiguracion(argv[2]);
        const auto resultados = ModuloEjecucion::ejecutar(instancia, configuracion, argv[3], stdout);
        if (argc == 5) ModuloEjecucion::escribirFormulacion(instancia, resultados, argv[4], stdout);
        return 0;
    } catch (const std::exception& error) {
        std::fprintf(stderr, "Error: %s\n", error.what());
        return 1;
    }
}
