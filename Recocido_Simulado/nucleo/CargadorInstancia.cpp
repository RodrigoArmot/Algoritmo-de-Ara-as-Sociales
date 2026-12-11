#include "nucleo/CargadorInstancia.h"

#include <map>
#include <stdexcept>

#include "nucleo/Csv.h"

namespace nucleo {
namespace {

using Parametros = std::map<std::string, std::string>;

Parametros leerParametros(const std::filesystem::path& ruta) {
    const csv::Tabla tabla = csv::leer(ruta);
    const auto cClave = static_cast<std::size_t>(tabla.columna("clave"));
    const auto cValor = static_cast<std::size_t>(tabla.columna("valor"));
    Parametros p;
    for (const auto& fila : tabla.filas) p[fila[cClave]] = fila[cValor];
    return p;
}

const std::string& requerido(const Parametros& p, const std::string& clave) {
    const auto it = p.find(clave);
    if (it == p.end()) throw std::runtime_error("parametros.csv: falta la clave '" + clave + "'");
    return it->second;
}

bool interruptor(const Parametros& p, const std::string& clave) {
    const auto it = p.find(clave);
    return it == p.end() || csv::aEntero(it->second, "parametros.csv (" + clave + ")") != 0;
}

int indiceEspecie(const std::vector<Especie>& especies, const std::string& simbolo, const std::string& origen) {
    for (std::size_t e = 0; e < especies.size(); ++e)
        if (especies[e].simbolo == simbolo) return static_cast<int>(e);
    throw std::runtime_error(origen + ": especie desconocida '" + simbolo + "'");
}

}  // namespace

ProblemaCargado CargadorInstancia::cargar(const std::filesystem::path& carpeta) {
    const Parametros p = leerParametros(carpeta / "parametros.csv");
    const int etapas = csv::aEntero(requerido(p, "etapas"), "parametros.csv (etapas)");
    const double V = csv::aReal(requerido(p, "V"), "parametros.csv (V)");
    const double Emax = csv::aReal(requerido(p, "Emax"), "parametros.csv (Emax)");
    const int k = csv::aEntero(requerido(p, "k"), "parametros.csv (k)");
    const double gamma = csv::aReal(requerido(p, "gamma"), "parametros.csv (gamma)");
    const double Kref = csv::aReal(requerido(p, "Kref"), "parametros.csv (Kref)");

    Configuracion configuracion;
    configuracion.dosisMinima = interruptor(p, "restriccion_dosis_minima");
    configuracion.conductividad = interruptor(p, "restriccion_conductividad");
    configuracion.cardinalidad = interruptor(p, "restriccion_cardinalidad");
    configuracion.normalizarCosto = interruptor(p, "normalizar_costo");

    const csv::Tabla tEspecies = csv::leer(carpeta / "especies.csv");
    std::vector<Especie> especies;
    {
        const auto cE = static_cast<std::size_t>(tEspecies.columna("especie"));
        const auto cA = static_cast<std::size_t>(tEspecies.columna("peso_atomico"));
        const auto cC = static_cast<std::size_t>(tEspecies.columna("carga_E_mas"));
        for (const auto& fila : tEspecies.filas) {
            Especie e;
            e.simbolo = fila[cE];
            e.pesoAtomico = csv::aReal(fila[cA], "especies.csv (" + e.simbolo + ")");
            e.cargaEmas = csv::aEntero(fila[cC], "especies.csv (" + e.simbolo + ")");
            especies.push_back(e);
        }
    }
    const int E = static_cast<int>(especies.size());

    Matriz Cmin(E, etapas), Cmax(E, etapas);
    {
        const csv::Tabla t = csv::leer(carpeta / "limites.csv");
        const auto cE = static_cast<std::size_t>(t.columna("especie"));
        const auto cS = static_cast<std::size_t>(t.columna("etapa"));
        const auto cMin = static_cast<std::size_t>(t.columna("Cmin"));
        const auto cMax = static_cast<std::size_t>(t.columna("Cmax"));
        Matriz visto(E, etapas, 0.0);
        for (const auto& fila : t.filas) {
            const int e = indiceEspecie(especies, fila[cE], "limites.csv");
            const int s = csv::aEntero(fila[cS], "limites.csv (etapa)") - 1;
            if (s < 0 || s >= etapas) throw std::runtime_error("limites.csv: etapa fuera de rango en " + fila[cE]);
            if (visto(e, s) != 0.0) throw std::runtime_error("limites.csv: límite repetido de " + fila[cE]);
            visto(e, s) = 1.0;
            Cmin(e, s) = csv::aReal(fila[cMin], "limites.csv (" + fila[cE] + ")");
            Cmax(e, s) = csv::aReal(fila[cMax], "limites.csv (" + fila[cE] + ")");
        }
        for (double v : visto.datos())
            if (v == 0.0) throw std::runtime_error("limites.csv: falta el límite de alguna especie en alguna etapa");
    }

    std::vector<double> C0(static_cast<std::size_t>(E), 0.0);
    if (std::filesystem::exists(carpeta / "agua.csv")) {
        const csv::Tabla t = csv::leer(carpeta / "agua.csv");
        const auto cE = static_cast<std::size_t>(t.columna("especie"));
        const auto cC = static_cast<std::size_t>(t.columna("C0"));
        for (const auto& fila : t.filas)
            C0[static_cast<std::size_t>(indiceEspecie(especies, fila[cE], "agua.csv"))] =
                csv::aReal(fila[cC], "agua.csv (" + fila[cE] + ")");
    }

    std::vector<Fertilizante> fertilizantes;
    {
        const csv::Tabla t = csv::leer(carpeta / "fertilizantes.csv");
        const auto cN = static_cast<std::size_t>(t.columna("nombre"));
        const auto cMw = static_cast<std::size_t>(t.columna("mw"));
        const auto cP = static_cast<std::size_t>(t.columna("precio"));
        const auto cEps = static_cast<std::size_t>(t.columna("epsilon"));
        const auto cDelta = static_cast<std::size_t>(t.columna("delta"));
        const bool conFormula = t.tieneColumna("formula");
        std::vector<std::size_t> cAtomos;
        for (const auto& e : especies) cAtomos.push_back(static_cast<std::size_t>(t.columna(e.simbolo)));
        for (const auto& fila : t.filas) {
            Fertilizante f;
            f.nombre = fila[cN];
            if (conFormula) f.formula = fila[static_cast<std::size_t>(t.columna("formula"))];
            const std::string contexto = "fertilizantes.csv (" + f.nombre + ")";
            f.mw = csv::aReal(fila[cMw], contexto);
            f.P = csv::aReal(fila[cP], contexto);
            f.epsilon = csv::aReal(fila[cEps], contexto);
            f.delta = csv::aReal(fila[cDelta], contexto);
            for (std::size_t c : cAtomos) f.n.push_back(csv::aEntero(fila[c], contexto));
            fertilizantes.push_back(std::move(f));
        }
    }

    const auto nombre = carpeta.filename().empty() ? carpeta.parent_path().filename() : carpeta.filename();
    ProblemaCargado problema{Instancia(nombre.u8string(), std::move(especies), std::move(fertilizantes),
                                       etapas, std::move(Cmin), std::move(Cmax), std::move(C0), V, Emax, k, gamma,
                                       Kref),
                             configuracion};
    problema.instancia.validar(problema.configuracion);
    return problema;
}

}  // namespace nucleo
