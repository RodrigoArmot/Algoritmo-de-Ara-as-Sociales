#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace nucleo::csv {

struct Tabla {
    std::vector<std::string> encabezado;
    std::vector<std::vector<std::string>> filas;
    std::string origen;

    int columna(const std::string& nombre) const;
    bool tieneColumna(const std::string& nombre) const;
};

Tabla leer(const std::filesystem::path& ruta);

double aReal(const std::string& texto, const std::string& contexto);
int aEntero(const std::string& texto, const std::string& contexto);

}
