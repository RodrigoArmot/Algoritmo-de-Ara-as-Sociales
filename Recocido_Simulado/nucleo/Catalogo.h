#pragma once

#include <filesystem>
#include <string>
#include <vector>

#include "nucleo/Fertilizante.h"

namespace nucleo {

class Catalogo {
public:
    struct Registro {
        std::string nombre;
        std::string formula;
        double mw = 0.0;
        double precio = 0.0;
        std::vector<int> atomos;
    };

    static Catalogo cargar(const std::filesystem::path& ruta);
    static std::vector<std::string> cargarNombres(const std::filesystem::path& ruta);

    Catalogo excluir(const std::vector<std::string>& nombres) const;

    std::vector<Fertilizante> fertilizantes(const std::vector<std::string>& especies, double epsilon,
                                            double delta) const;

    int tamano() const { return static_cast<int>(registros_.size()); }
    const Registro& registro(int i) const { return registros_.at(static_cast<std::size_t>(i)); }
    const std::vector<std::string>& especies() const { return especies_; }
    int indice(const std::string& nombre) const;

private:
    std::vector<std::string> especies_;
    std::vector<Registro> registros_;
};

}  // namespace nucleo
