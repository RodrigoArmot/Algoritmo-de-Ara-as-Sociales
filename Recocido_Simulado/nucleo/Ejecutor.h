#pragma once

#include <algorithm>
#include <atomic>
#include <exception>
#include <mutex>
#include <thread>
#include <vector>

namespace nucleo {

template <class Resultado, class Tarea>
std::vector<Resultado> ejecutarEnParalelo(int n, int hilos, Tarea tarea) {
    std::vector<Resultado> resultados(static_cast<std::size_t>(std::max(n, 0)));
    std::atomic<int> siguiente{0};
    std::exception_ptr error;
    std::mutex mutexError;

    auto trabajador = [&]() {
        for (int i = siguiente++; i < n; i = siguiente++) {
            try {
                resultados[static_cast<std::size_t>(i)] = tarea(i);
            } catch (...) {
                std::lock_guard<std::mutex> cerrojo(mutexError);
                if (!error) error = std::current_exception();
            }
        }
    };

    hilos = std::max(1, std::min(hilos, n));
    if (hilos == 1) {
        trabajador();
    } else {
        std::vector<std::thread> grupo;
        for (int h = 0; h < hilos; ++h) grupo.emplace_back(trabajador);
        for (auto& t : grupo) t.join();
    }
    if (error) std::rethrow_exception(error);
    return resultados;
}

}  // namespace nucleo
