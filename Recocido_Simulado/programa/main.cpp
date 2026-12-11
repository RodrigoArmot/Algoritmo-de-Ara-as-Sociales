#include <cstdio>
#include <exception>
#include <iostream>
#include <string>

#include "programa/Argumentos.h"
#include "programa/Modos.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

namespace {

const char* const USO = R"(Uso: recocido_simulado <modo> [instancia] [opciones]

Modos
  recocido      Recocido simulado de Guerra Ibarra et al. (2026)
  validacion    Réplica de la Tabla 5 de Guerra Ibarra et al.

La instancia es una carpeta de datos/instancias (completa o gi_exp1) o una ruta.
Las rutas de salida relativas se toman desde la carpeta del proyecto.
«recocido_simulado <modo> --ayuda» muestra las opciones de cada modo.

Ejemplos
  recocido_simulado recocido completa --repeticiones 30
  recocido_simulado validacion
)";

#ifdef _WIN32
struct ConsolaUtf8 {
    UINT anterior = GetConsoleOutputCP();
    ConsolaUtf8() { SetConsoleOutputCP(CP_UTF8); }
    ~ConsolaUtf8() { SetConsoleOutputCP(anterior); }
};
#endif

}  // namespace

int main(int argc, char** argv) {
#ifdef _WIN32
    const ConsolaUtf8 consola;
#endif
    if (argc < 2) {
        std::fputs(USO, stdout);
        return 2;
    }
    const std::string modo = argv[1];
    try {
        const programa::Argumentos args(argc - 1, argv + 1);
        if (modo == "recocido") return programa::modoRecocido(args);
        if (modo == "validacion") return programa::modoValidacion(args);
        if (modo == "ayuda" || modo == "--ayuda" || modo == "-h" || modo == "--help") {
            std::fputs(USO, stdout);
            return 0;
        }
        std::cerr << "Modo desconocido: " << modo << "\n\n" << USO;
        return 2;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
