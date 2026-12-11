#pragma once

#include <vector>

#include "nucleo/Configuracion.h"
#include "nucleo/Instancia.h"
#include "nucleo/Solucion.h"

namespace nucleo {

struct InformeReparacion {
    std::vector<double> cationesAntes;
    std::vector<double> lambda;
    std::vector<double> aporteRelativo;
    std::vector<int> retirados;
};

class OperadorReparacion {
public:
    OperadorReparacion(const Instancia& instancia, const Configuracion& configuracion)
        : instancia_(&instancia), configuracion_(configuracion) {}

    InformeReparacion reparar(Solucion& solucion) const;

    double sumaCationes(const Solucion& solucion, int etapa) const;
    double aporteRelativo(const Solucion& solucion, int f) const;

private:
    const Instancia* instancia_;
    Configuracion configuracion_;
};

}  // namespace nucleo
