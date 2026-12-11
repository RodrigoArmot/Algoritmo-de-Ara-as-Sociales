#pragma once

#include <filesystem>
#include <fstream>
#include <string>

#include "nucleo/CargadorInstancia.h"
#include "programa/Argumentos.h"
#include "recocido/ParametrosRecocido.h"

namespace programa {

std::filesystem::path carpetaInstancia(const std::string& argumento);

nucleo::ProblemaCargado cargarProblema(const Argumentos& args);

recocido::ParametrosRecocido parametrosRecocido(const Argumentos& args, const nucleo::Configuracion& configuracion);

std::string nombreArranque(recocido::ParametrosRecocido::Arranque arranque);

std::ofstream abrirSalida(const std::string& ruta);

}  // namespace programa
