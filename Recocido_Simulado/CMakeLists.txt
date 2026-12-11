cmake_minimum_required(VERSION 3.20)
project(RecocidoSimulado LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

add_compile_options(-Wall -Wextra -Wpedantic)
if(MINGW)
    add_link_options(-static-libgcc -static-libstdc++)
    get_filename_component(MINGW_BIN "${CMAKE_CXX_COMPILER}" DIRECTORY)
endif()

function(copiar_dll_de_hilos objetivo)
    if(MINGW AND EXISTS "${MINGW_BIN}/libwinpthread-1.dll")
        add_custom_command(TARGET ${objetivo} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "${MINGW_BIN}/libwinpthread-1.dll"
                    "$<TARGET_FILE_DIR:${objetivo}>")
    endif()
endfunction()

# Pruebas de Google Test
include(FetchContent)
FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
include(GoogleTest)

function(agregar_pruebas objetivo)
    add_executable(${objetivo} ${ARGN})
    target_link_libraries(${objetivo} PRIVATE GTest::gtest_main)
    copiar_dll_de_hilos(${objetivo})
    gtest_discover_tests(${objetivo} DISCOVERY_TIMEOUT 60)
endfunction()

# Núcleo: instancia, función objetivo y reparación
add_subdirectory(nucleo)

# Recocido simulado
add_subdirectory(recocido)

# Programa
add_subdirectory(programa)
