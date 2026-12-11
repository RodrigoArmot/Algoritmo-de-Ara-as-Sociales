#pragma once

#include <filesystem>
#include <string>

namespace nucleo {

std::filesystem::path rutaProyecto();

inline std::filesystem::path rutaDatos() { return rutaProyecto() / "datos"; }
inline std::filesystem::path rutaInstancia(const std::string& nombre) {
    return rutaDatos() / "instancias" / nombre;
}

}  // namespace nucleo
