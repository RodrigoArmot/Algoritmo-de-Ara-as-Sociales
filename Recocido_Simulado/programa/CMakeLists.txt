add_executable(recocido_simulado
    main.cpp
    Opciones.cpp
    ModoRecocido.cpp
    ModoValidacion.cpp
)
target_link_libraries(recocido_simulado PRIVATE recocido)
copiar_dll_de_hilos(recocido_simulado)
