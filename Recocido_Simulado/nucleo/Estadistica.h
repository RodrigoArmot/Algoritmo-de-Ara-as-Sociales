#pragma once

#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>

namespace nucleo {

struct Resumen {
    int n = 0;
    double minimo = std::numeric_limits<double>::quiet_NaN();
    double maximo = std::numeric_limits<double>::quiet_NaN();
    double media = std::numeric_limits<double>::quiet_NaN();
    double desviacion = std::numeric_limits<double>::quiet_NaN();
};

inline Resumen resumir(const std::vector<double>& x) {
    Resumen r;
    r.n = static_cast<int>(x.size());
    if (x.empty()) return r;
    r.minimo = *std::min_element(x.begin(), x.end());
    r.maximo = *std::max_element(x.begin(), x.end());
    double suma = 0.0;
    for (double v : x) suma += v;
    r.media = suma / r.n;
    if (r.n > 1) {
        double cuadrados = 0.0;
        for (double v : x) cuadrados += (v - r.media) * (v - r.media);
        r.desviacion = std::sqrt(cuadrados / (r.n - 1));
    }
    return r;
}

}  // namespace nucleo
