#include "programa/Opciones.h"

#include <cstdio>
#include <stdexcept>

#include "nucleo/Rutas.h"

namespace programa {

std::filesystem::path carpetaInstancia(const std::string& argumento) {
    const std::filesystem::path p(argumento);
    if (std::filesystem::exists(p)) return p;
    const auto enRaiz = nucleo::rutaProyecto() / p;
    if (std::filesystem::exists(enRaiz)) return enRaiz;
    const auto porNombre = nucleo::rutaInstancia(argumento);
    if (std::filesystem::exists(porNombre)) return porNombre;
    throw std::invalid_argument("No existe la instancia " + argumento);
}

nucleo::ProblemaCargado cargarProblema(const Argumentos& args) {
    auto problema = nucleo::CargadorInstancia::cargar(carpetaInstancia(args.posicionales().at(0)));
    if (args.tiene("gamma")) problema.instancia.fijarGamma(args.real("gamma", problema.instancia.gamma()));
    return problema;
}

recocido::ParametrosRecocido parametrosRecocido(const Argumentos& args, const nucleo::Configuracion& configuracion) {
    using Arranque = recocido::ParametrosRecocido::Arranque;
    recocido::ParametrosRecocido p;
    const bool conRestricciones = configuracion.dosisMinima || configuracion.conductividad || configuracion.cardinalidad;
    const std::string arranque = args.texto("arranque", conRestricciones ? "poblacion" : "gi");
    if (arranque != "gi" && arranque != "poblacion") throw std::invalid_argument("--arranque es gi o poblacion");
    p.arranque = arranque == "gi" ? Arranque::GuerraIbarra : Arranque::PoblacionInicial;
    p.p = args.real("p", p.p);
    p.I = args.entero("I", p.I);
    p.n = args.entero("n", p.n);
    p.tf = args.real("tf", p.tf);
    p.Ev = args.real("Ev", p.Ev);
    using P = recocido::ParametrosRecocido;
    const std::string vecino = args.texto("vecino", "todos");
    const std::string aceptacion = args.texto("aceptacion", "metropolis");
    const std::string perturbacion = args.texto("perturbacion", "decreciente");
    const std::string delta = args.texto("delta", "pareja");
    if (vecino != "todos" && vecino != "uno") throw std::invalid_argument("--vecino es todos o uno");
    if (aceptacion != "metropolis" && aceptacion != "mejoras")
        throw std::invalid_argument("--aceptacion es metropolis o mejoras");
    if (perturbacion != "decreciente" && perturbacion != "fija")
        throw std::invalid_argument("--perturbacion es decreciente o fija");
    if (delta != "pareja" && delta != "media") throw std::invalid_argument("--delta es pareja o media");
    p.vecino = vecino == "uno" ? P::Vecino::Uno : P::Vecino::Todos;
    p.aceptacion = aceptacion == "mejoras" ? P::Aceptacion::SoloMejoras : P::Aceptacion::Metropolis;
    p.perturbacion = perturbacion == "fija" ? P::Perturbacion::Fija : P::Perturbacion::Decreciente;
    p.deltaInicial = delta == "media" ? P::DeltaInicial::Media : P::DeltaInicial::UnaPareja;
    p.activar = args.tiene("activar");
    return p;
}

std::string nombreArranque(recocido::ParametrosRecocido::Arranque arranque) {
    return arranque == recocido::ParametrosRecocido::Arranque::GuerraIbarra ? "gi" : "poblacion";
}

int mostrarUso(const char* uso) {
    std::fputs(uso, stdout);
    return 0;
}

int errorDeUso(const char* uso) {
    std::fputs(uso, stderr);
    return 2;
}

std::ofstream abrirSalida(const std::string& ruta) {
    std::filesystem::path p(ruta);
    if (p.is_relative()) p = nucleo::rutaProyecto() / p;
    if (p.has_parent_path()) std::filesystem::create_directories(p.parent_path());
    std::ofstream archivo(p);
    if (!archivo) throw std::runtime_error("No se pudo escribir " + p.u8string());
    return archivo;
}

}  // namespace programa
