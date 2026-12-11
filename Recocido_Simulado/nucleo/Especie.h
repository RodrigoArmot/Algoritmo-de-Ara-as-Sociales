#pragma once

#include <string>

namespace nucleo {

struct Especie {
    std::string simbolo;
    double pesoAtomico = 0.0;
    int cargaEmas = 0;

    bool enEmas() const { return cargaEmas > 0; }
    double pesoEquivalente() const { return pesoAtomico / cargaEmas; }
};

}  // namespace nucleo
