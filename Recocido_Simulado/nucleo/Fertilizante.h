#pragma once

#include <string>
#include <vector>

namespace nucleo {

struct Fertilizante {
    std::string nombre;
    std::string formula;
    double mw = 0.0;
    double P = 0.0;
    double epsilon = 0.0;
    double delta = 0.0;
    std::vector<int> n;
};

}  // namespace nucleo
