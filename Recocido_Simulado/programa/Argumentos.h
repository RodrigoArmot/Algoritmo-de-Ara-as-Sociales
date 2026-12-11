#pragma once

#include <map>
#include <string>
#include <thread>
#include <vector>

#include "nucleo/Csv.h"

namespace programa {

class Argumentos {
public:
    Argumentos(int argc, char** argv) {
        for (int i = 1; i < argc; ++i) {
            const std::string a = argv[i];
            if (a.rfind("--", 0) == 0) {
                const bool conValor = i + 1 < argc && std::string(argv[i + 1]).rfind("--", 0) != 0;
                opciones_[a.substr(2)] = conValor ? argv[++i] : "1";
            } else {
                posicionales_.push_back(a);
            }
        }
    }

    const std::vector<std::string>& posicionales() const { return posicionales_; }
    bool tiene(const std::string& clave) const { return opciones_.count(clave) != 0; }
    std::string texto(const std::string& clave, const std::string& omision) const {
        const auto it = opciones_.find(clave);
        return it == opciones_.end() ? omision : it->second;
    }
    double real(const std::string& clave, double omision) const {
        return tiene(clave) ? nucleo::csv::aReal(opciones_.at(clave), "--" + clave) : omision;
    }
    int entero(const std::string& clave, int omision) const {
        return tiene(clave) ? nucleo::csv::aEntero(opciones_.at(clave), "--" + clave) : omision;
    }
    int hilos() const {
        const int n = static_cast<int>(std::thread::hardware_concurrency());
        return entero("hilos", n > 0 ? n : 1);
    }

private:
    std::vector<std::string> posicionales_;
    std::map<std::string, std::string> opciones_;
};

}  // namespace programa
