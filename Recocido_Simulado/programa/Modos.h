#pragma once

#include "programa/Argumentos.h"

namespace programa {

int modoRecocido(const Argumentos& args);
int modoValidacion(const Argumentos& args);

int mostrarUso(const char* uso);
int errorDeUso(const char* uso);

}  // namespace programa
