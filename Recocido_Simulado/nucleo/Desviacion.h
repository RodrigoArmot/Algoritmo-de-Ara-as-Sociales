#pragma once

#include <algorithm>

namespace nucleo {

inline double holguraDefecto(double C, double Cmin) { return std::max(0.0, Cmin - C); }
inline double holguraExceso(double C, double Cmax) { return std::max(0.0, C - Cmax); }

}  // namespace nucleo
