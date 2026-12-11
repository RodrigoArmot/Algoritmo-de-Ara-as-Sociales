#include "nucleo/Rutas.h"

#include <stdexcept>

namespace nucleo {

std::filesystem::path rutaProyecto() {
    namespace fs = std::filesystem;
    for (fs::path p = fs::current_path(); !p.empty(); p = p.parent_path()) {
        if (fs::exists(p / "datos" / "catalogo_guerra_ibarra.csv")) return p;
        if (p == p.root_path()) break;
    }
    throw std::runtime_error("No se encontró la carpeta del proyecto (con datos/catalogo_guerra_ibarra.csv) "
                             "desde la carpeta de trabajo hacia arriba");
}

}  // namespace nucleo
