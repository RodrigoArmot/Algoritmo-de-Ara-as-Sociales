#pragma once

#include <cstdint>
#include <string>

namespace nucleo::semilla {

inline std::uint64_t splitmix64(std::uint64_t x) {
    x += 0x9E3779B97F4A7C15ULL;
    x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ULL;
    x = (x ^ (x >> 27)) * 0x94D049BB133111EBULL;
    return x ^ (x >> 31);
}

inline std::uint64_t fnv1a64(const std::string& texto) {
    std::uint64_t h = 0xCBF29CE484222325ULL;
    for (unsigned char c : texto) {
        h ^= c;
        h *= 0x100000001B3ULL;
    }
    return h;
}

inline std::uint64_t derivar(const std::string& caso, std::uint64_t repeticion) {
    return splitmix64(fnv1a64(caso) ^ repeticion);
}

inline std::string caso(const std::string& instancia, const std::string& algoritmo, double gamma) {
    return instancia + "/" + algoritmo + "/gamma=" + std::to_string(gamma);
}

}
