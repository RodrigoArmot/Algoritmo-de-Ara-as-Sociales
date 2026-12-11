#pragma once

namespace nucleo {

struct Configuracion {
    bool dosisMinima = true;
    bool conductividad = true;
    bool cardinalidad = true;
    bool normalizarCosto = true;

    static Configuracion completa() { return {}; }
    static Configuracion guerraIbarra() { return {false, false, false, false}; }
};

}  // namespace nucleo
