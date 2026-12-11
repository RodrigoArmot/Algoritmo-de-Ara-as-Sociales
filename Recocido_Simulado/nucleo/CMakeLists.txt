add_library(nucleo STATIC
    Aleatorio.cpp
    CargadorInstancia.cpp
    Catalogo.cpp
    Csv.cpp
    FuncionObjetivo.cpp
    Instancia.cpp
    OperadorReparacion.cpp
    PosicionInicial.cpp
    Rutas.cpp
    Solucion.cpp
)
target_include_directories(nucleo PUBLIC ${PROJECT_SOURCE_DIR})
find_package(Threads REQUIRED)
target_link_libraries(nucleo PUBLIC Threads::Threads)
