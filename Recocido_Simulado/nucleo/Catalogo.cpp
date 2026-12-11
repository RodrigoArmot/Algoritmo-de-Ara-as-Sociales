#include "nucleo/Catalogo.h"

#include <algorithm>
#include <stdexcept>

#include "nucleo/Csv.h"

namespace nucleo {

Catalogo Catalogo::cargar(const std::filesystem::path& ruta) {
    const csv::Tabla tabla = csv::leer(ruta);
    const int cNombre = tabla.columna("nombre");
    const int cFormula = tabla.columna("formula");
    const int cMw = tabla.columna("mw");
    const int cPrecio = tabla.columna("precio");

    Catalogo catalogo;
    std::vector<int> columnasAtomos;
    for (int i = 0; i < static_cast<int>(tabla.encabezado.size()); ++i) {
        if (i == cNombre || i == cFormula || i == cMw || i == cPrecio) continue;
        catalogo.especies_.push_back(tabla.encabezado[static_cast<std::size_t>(i)]);
        columnasAtomos.push_back(i);
    }
    for (const auto& fila : tabla.filas) {
        Registro r;
        r.nombre = fila[static_cast<std::size_t>(cNombre)];
        r.formula = fila[static_cast<std::size_t>(cFormula)];
        const std::string contexto = tabla.origen + " (" + r.nombre + ")";
        r.mw = csv::aReal(fila[static_cast<std::size_t>(cMw)], contexto);
        r.precio = csv::aReal(fila[static_cast<std::size_t>(cPrecio)], contexto);
        for (int c : columnasAtomos) r.atomos.push_back(csv::aEntero(fila[static_cast<std::size_t>(c)], contexto));
        if (catalogo.indice(r.nombre) != -1)
            throw std::runtime_error(tabla.origen + ": fertilizante repetido: " + r.nombre);
        catalogo.registros_.push_back(std::move(r));
    }
    return catalogo;
}

std::vector<std::string> Catalogo::cargarNombres(const std::filesystem::path& ruta) {
    const csv::Tabla tabla = csv::leer(ruta);
    const auto c = static_cast<std::size_t>(tabla.columna("nombre"));
    std::vector<std::string> nombres;
    for (const auto& fila : tabla.filas) nombres.push_back(fila[c]);
    return nombres;
}

Catalogo Catalogo::excluir(const std::vector<std::string>& nombres) const {
    for (const auto& n : nombres)
        if (indice(n) == -1) throw std::invalid_argument("No está en el catálogo: " + n);
    Catalogo resto;
    resto.especies_ = especies_;
    for (const auto& r : registros_)
        if (std::find(nombres.begin(), nombres.end(), r.nombre) == nombres.end()) resto.registros_.push_back(r);
    return resto;
}

std::vector<Fertilizante> Catalogo::fertilizantes(const std::vector<std::string>& especies, double epsilon,
                                                  double delta) const {
    std::vector<std::size_t> columna;
    for (const auto& e : especies) {
        const auto it = std::find(especies_.begin(), especies_.end(), e);
        if (it == especies_.end()) throw std::invalid_argument("El catálogo no tiene la especie " + e);
        columna.push_back(static_cast<std::size_t>(it - especies_.begin()));
    }
    std::vector<Fertilizante> lista;
    for (const auto& r : registros_) {
        Fertilizante f;
        f.nombre = r.nombre;
        f.formula = r.formula;
        f.mw = r.mw;
        f.P = r.precio;
        f.epsilon = epsilon;
        f.delta = delta;
        for (std::size_t c : columna) f.n.push_back(r.atomos[c]);
        lista.push_back(std::move(f));
    }
    return lista;
}

int Catalogo::indice(const std::string& nombre) const {
    for (std::size_t i = 0; i < registros_.size(); ++i)
        if (registros_[i].nombre == nombre) return static_cast<int>(i);
    return -1;
}

}  // namespace nucleo
