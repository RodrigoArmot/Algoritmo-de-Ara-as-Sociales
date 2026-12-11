#include "nucleo/Aleatorio.h"

#include <numeric>
#include <stdexcept>
#include <utility>

namespace nucleo {

int Aleatorio::entero(int n) {
    if (n <= 0) throw std::invalid_argument("Aleatorio::entero necesita n > 0");
    const int i = static_cast<int>(uniforme() * n);
    return i < n ? i : n - 1;
}

std::vector<int> Aleatorio::muestra(int n, int k) {
    if (k < 0 || k > n) throw std::invalid_argument("Aleatorio::muestra necesita 0 ≤ k ≤ n");
    std::vector<int> indices(static_cast<std::size_t>(n));
    std::iota(indices.begin(), indices.end(), 0);
    for (int i = 0; i < k; ++i) {
        const int j = i + entero(n - i);
        std::swap(indices[static_cast<std::size_t>(i)], indices[static_cast<std::size_t>(j)]);
    }
    indices.resize(static_cast<std::size_t>(k));
    return indices;
}

}  // namespace nucleo
