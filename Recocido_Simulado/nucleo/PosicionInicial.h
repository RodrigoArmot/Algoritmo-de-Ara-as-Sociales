#pragma once

#include "nucleo/Aleatorio.h"
#include "nucleo/Configuracion.h"
#include "nucleo/Instancia.h"
#include "nucleo/Solucion.h"

namespace nucleo {

Solucion posicionInicial(const Instancia& instancia, const Configuracion& configuracion, Aleatorio& azar);

}  // namespace nucleo
