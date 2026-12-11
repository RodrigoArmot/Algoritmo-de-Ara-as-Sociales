#pragma once

#include <filesystem>

#include "nucleo/Configuracion.h"
#include "nucleo/Instancia.h"

namespace nucleo {

struct ProblemaCargado {
    Instancia instancia;
    Configuracion configuracion;
};

class CargadorInstancia {
public:
    static ProblemaCargado cargar(const std::filesystem::path& carpeta);
};

}  // namespace nucleo
