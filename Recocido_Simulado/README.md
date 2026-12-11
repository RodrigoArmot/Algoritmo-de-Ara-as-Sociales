# Recocido_Simulado

Implementación del recocido simulado de Guerra Ibarra et al. con el que se compara el Algoritmo de Arañas Sociales en el capítulo 7. Compila sola: incluye el núcleo del proyecto completo de formulación (instancia, función objetivo y operador de reparación) y un programa, `recocido_simulado`, con los modos `recocido` y `validacion`. Los resultados coinciden byte a byte con los del programa `formulacion recocido` del proyecto completo.

## 1. Contenido de la carpeta

| Carpeta o archivo | Contenido |
|---|---|
| `recocido/ParametrosRecocido.h` | Parámetros de control (dosis inicial, perturbación, probabilidad inicial de aceptación, temperatura final, estados de energía y candidatas por temperatura) y variantes de vecindad, aceptación, perturbación y activación de dosis |
| `recocido/RecocidoSimulado.h`, `recocido/RecocidoSimulado.cpp` | Algoritmo: solución inicial, vecino, aceptación y enfriamiento |
| `recocido/barrido/` | Barrido de parámetros con que se intentó reproducir la Tabla 5 de Guerra Ibarra et al. |
| `recocido/pruebas/` | Pruebas unitarias con Google Test: 16 del recocido y 10 del barrido |
| `nucleo/` | Instancia, solución, función objetivo, operador de reparación, población inicial y semillas, del proyecto completo |
| `programa/` | Programa `recocido_simulado` |
| `datos/` | Instancias `completa` (tres etapas) y `gi_exp1` (experimento 1 de Guerra Ibarra et al.), catálogo y Tablas 5 y 6 del artículo |
| `CMakeLists.txt` | Compilación del núcleo, del recocido, del programa y de las pruebas |

## 2. Compilar

En CLion: *File → Open*, elegir la carpeta `Recocido_Simulado`, añadir el perfil **Release** y *Build → Build Project*. La primera vez CMake descarga Google Test v1.17.0. Se generan `recocido_simulado` y `pruebas_recocido` en `cmake-build-release`.

Desde una terminal (Linux):

```
cmake -S . -B build
cmake --build build
```

## 3. Ejecutar

Desde la carpeta `Recocido_Simulado`:

```
cmake-build-release/recocido_simulado recocido completa --repeticiones 30
cmake-build-release/recocido_simulado validacion
cmake-build-release/pruebas_recocido
```

- `recocido <instancia>`: 30 ejecuciones del recocido sobre una instancia, por su nombre en `datos/instancias` o por su ruta (por ejemplo, una de `../Generador_Instancias/instancias`). `--salida archivo.csv` guarda una fila por ejecución.
- `validacion`: el recocido sobre el experimento 1 de Guerra Ibarra et al., con cada γ de su Tabla 5. Escribe en `resultados/recocido/`.
- `recocido_simulado <modo> --ayuda` muestra las opciones de cada modo.

Sin opciones se usan los parámetros publicados (p = 0,8, n = 100, I = 1000, t_f = 1, Ev = 0,15). La configuración calibrada del capítulo 7, con el mismo presupuesto de 30 000 evaluaciones que el Algoritmo de Arañas Sociales, es:

```
cmake-build-release/recocido_simulado recocido completa --repeticiones 30 --p 0.95 --n 500 --I 59 --tf 1e-05 --Ev 0.1 --aceptacion mejoras --perturbacion fija --activar
```
