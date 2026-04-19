# bd-word-count

WordCount paralelo en C++20 para archivos de texto a escala Big Data.

## Descripción

Implementación del algoritmo WordCount sin frameworks externos.
Usa `std::thread` para paralelismo a nivel de CPU, procesando el
archivo en chunks de 256MB con un mapa de frecuencias por hilo.

## Estructura

```
bd-word-count/
├── CMakeLists.txt
├── README.md
├── src/
│   ├── main.cpp          # punto de entrada, orquesta las fases
│   ├── reader.hpp        # lectura del archivo en chunks
│   ├── counter.hpp       # conteo de palabras por chunk
│   └── merger.hpp        # merge paralelo de mapas parciales
├── scripts/
│   ├── generate_data.py  # genera archivos de prueba
│   └── data/
│       ├── sample_0_001MB.txt  # prueba mínima
│       ├── sample_10MB.txt     # prueba mediana
│       └── sample_18GB.txt     # archivo principal (no versionado)
└── tests/
    └── TestWordCount.cpp       # tests con Google Test
```

## Requisitos

- C++20
- CMake 4.1+
- GCC 15.0 (MinGW-w64 UCRT64)
- Google Test 1.17.0
- Python 3.x (solo para generar datos de prueba)

### Instalación de Google Test (MSYS2 UCRT64)

```powershell
pacman -S mingw-w64-ucrt-x86_64-gtest
```

## Compilar

```powershell
# Compilar wordcount principal
cmake --build cmake-build-debug --target bd_word_count

# Compilar tests
cmake --build cmake-build-debug --target tests
```

## Generar datos de prueba

```powershell
python3 scripts/generate_data.py
```

> Para generar 18GB editar `TARGET_MB = 18 * 1024` en el script.

## Uso

```powershell
./cmake-build-debug/bd_word_count.exe <ruta/al/archivo.txt>
```

### Ejemplo con archivo mínimo

```powershell
./cmake-build-debug/bd_word_count.exe ../scripts/data/sample_0_001MB.txt
```

## Testing

```powershell
./cmake-build-debug/tests.exe
```

### Resultado esperado

```
[==========] Running 7 tests from 2 test suites.
[----------] 4 tests from WordCounter
[ RUN      ] WordCounter.ConteoBasico
[       OK ] WordCounter.ConteoBasico (0 ms)
[ RUN      ] WordCounter.Normalizacion
[       OK ] WordCounter.Normalizacion (0 ms)
[ RUN      ] WordCounter.TextoVacio
[       OK ] WordCounter.TextoVacio (0 ms)
[ RUN      ] WordCounter.SoloPuntuacion
[       OK ] WordCounter.SoloPuntuacion (0 ms)
[----------] 3 tests from Merger
[ RUN      ] Merger.MergeBasico
[       OK ] Merger.MergeBasico (1 ms)
[ RUN      ] Merger.MergeMapaVacio
[       OK ] Merger.MergeMapaVacio (0 ms)
[ RUN      ] Merger.MergeUnSoloMapa
[       OK ] Merger.MergeUnSoloMapa (0 ms)
[==========] 7 tests from 2 test suites ran.
[  PASSED  ] 7 tests.
```

### Cobertura de tests

| Test                          | Qué verifica                                              |
|-------------------------------|-----------------------------------------------------------|
| `WordCounter.ConteoBasico`    | Ejemplo exacto de la guía: `"hola mundo hola big data"`   |
| `WordCounter.Normalizacion`   | Mayúsculas y puntuación se unifican                       |
| `WordCounter.TextoVacio`      | Entrada vacía no rompe el programa                        |
| `WordCounter.SoloPuntuacion`  | Solo signos produce mapa vacío                            |
| `Merger.MergeBasico`          | Suma correcta de frecuencias entre mapas                  |
| `Merger.MergeMapaVacio`       | Un mapa vacío no altera el resultado                      |
| `Merger.MergeUnSoloMapa`      | Un solo mapa se retorna intacto                           |

## Resultados (18GB, 16 hilos, Windows 11)

| Fase    | Tiempo  |
|---------|---------|
| Lectura | 57.32s  |
| Conteo  | 300.11s |
| Merge   | 0.009s  |
| Total   | 357.44s |

Chunks: 72 × 256MB  
Hilos: 16 (`hardware_concurrency`)

## Decisiones de diseño

- **Sin frameworks**: solo stdlib de C++20
- **`std::unordered_map` por hilo**: O(1) amortizado, sin contención entre hilos
- **Batches de hilos**: se lanzan N hilos (N = núcleos), se esperan,
  luego el siguiente batch simple y predecible
- **Merge paralelo**: las keys se distribuyen entre hilos para
  sumar frecuencias sin locks

## Lenguaje y herramientas

| Item        | Versión                   |
|-------------|---------------------------|
| C++         | C++20                     |
| CMake       | 4.1+                      |
| Compilador  | GCC 15.0 MinGW-w64 UCRT64 |
| IDE         | CLion 2025                |
| Google Test | 1.17.0                    |
| SO prueba   | Windows 11                |
| CPU prueba  | 16 hilos                  |