#include "nucleo/Csv.h"

#include <charconv>
#include <fstream>
#include <stdexcept>

namespace nucleo::csv {
namespace {

std::string recortar(const std::string& texto) {
    const char* blancos = " \t\r\n";
    const auto inicio = texto.find_first_not_of(blancos);
    if (inicio == std::string::npos) return "";
    const auto fin = texto.find_last_not_of(blancos);
    return texto.substr(inicio, fin - inicio + 1);
}

std::vector<std::string> separar(const std::string& linea) {
    std::vector<std::string> campos;
    std::size_t inicio = 0;
    while (true) {
        const auto coma = linea.find(',', inicio);
        campos.push_back(recortar(linea.substr(inicio, coma - inicio)));
        if (coma == std::string::npos) break;
        inicio = coma + 1;
    }
    return campos;
}

}  // namespace

int Tabla::columna(const std::string& nombre) const {
    for (std::size_t i = 0; i < encabezado.size(); ++i)
        if (encabezado[i] == nombre) return static_cast<int>(i);
    throw std::runtime_error(origen + ": falta la columna '" + nombre + "'");
}

bool Tabla::tieneColumna(const std::string& nombre) const {
    for (const auto& c : encabezado)
        if (c == nombre) return true;
    return false;
}

Tabla leer(const std::filesystem::path& ruta) {
    std::ifstream archivo(ruta, std::ios::binary);
    if (!archivo) throw std::runtime_error("No se pudo abrir " + ruta.u8string());

    Tabla tabla;
    tabla.origen = ruta.filename().u8string();
    std::string linea;
    bool primera = true;
    while (std::getline(archivo, linea)) {
        if (primera && linea.rfind("\xEF\xBB\xBF", 0) == 0) linea.erase(0, 3);
        if (recortar(linea).empty()) continue;
        auto campos = separar(linea);
        if (primera) {
            tabla.encabezado = std::move(campos);
            primera = false;
            continue;
        }
        if (campos.size() != tabla.encabezado.size())
            throw std::runtime_error(tabla.origen + ": una fila tiene " + std::to_string(campos.size()) +
                                     " campos y el encabezado " +
                                     std::to_string(tabla.encabezado.size()));
        tabla.filas.push_back(std::move(campos));
    }
    if (primera) throw std::runtime_error(tabla.origen + ": el archivo está vacío");
    return tabla;
}

double aReal(const std::string& texto, const std::string& contexto) {
    double valor = 0.0;
    const char* fin = texto.data() + texto.size();
    const auto [ptr, error] = std::from_chars(texto.data(), fin, valor);
    if (error != std::errc() || ptr != fin || texto.empty())
        throw std::runtime_error(contexto + ": '" + texto + "' no es un número");
    return valor;
}

int aEntero(const std::string& texto, const std::string& contexto) {
    int valor = 0;
    const char* fin = texto.data() + texto.size();
    const auto [ptr, error] = std::from_chars(texto.data(), fin, valor);
    if (error != std::errc() || ptr != fin || texto.empty())
        throw std::runtime_error(contexto + ": '" + texto + "' no es un entero");
    return valor;
}

}
