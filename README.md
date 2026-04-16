# bd-word-count

WordCount paralelo en C++20 para archivos de texto a escala Big Data.

## Descripción

Implementación del algoritmo WordCount sin frameworks externos.
Usa std::thread para paralelismo a nivel de CPU, procesando el
archivo en chunks de 256MB con un mapa de frecuencias por hilo.

## Estructura


```powershell
bd-word-count/
├── CMakeLists.txt
├── README.md
├── src/
│   ├── main.cpp       # punto de entrada, orquesta las fases
│   ├── reader.hpp     # lectura del archivo en chunks
│   ├── counter.hpp    # conteo de palabras por chunk
│   └── merger.hpp     # merge paralelo de mapas parciales
├── scripts/
│   ├── generate_data.py          # genera archivos de prueba
│   └── data/
│       ├── sample_0_001MB.txt    # prueba mínima
│       ├── sample_10MB.txt       # prueba mediana
│       └── sample_18GB.txt       # archivo principal (no versionado)
├── tests/                        # carpeta reservada para pruebas
└── cmake-build-debug/            # generado por CLion (no versionado)
```
## Requisitos

- C++20
- CMake 4.1+
- Python 3.x (solo para generar datos de prueba)
- Compilador GCC 15.0 (MinGW-w64 UCRT64)

## Compilar

```powershell
mkdir cmake-build-debug && cd cmake-build-debug
cmake ..
cmake --build .
```

## Uso

```powershell
./bd_word_count <ruta/al/archivo.txt>
```
### Ejemplo
Archivo que se genera en el proyecto
```powershell
../scripts/data/sample_0_001MB.txt
```
## Generar datos de prueba

# Archivo pequeño (~10MB)
```powershell
python3 scripts/generate_data.py
```

# Archivo grande (~18GB) editar TARGET_MB en el script
```powershell
python3 scripts/generate_data.py
```

## Resultados (18GB, 16 hilos, Windows 11)

| Fase    | Tiempo   |
|---------|----------|
| Lectura | 41.21s   |
| Conteo  | 236.76s  |
| Merge   | 0.004s   |
| Total   | 277.98s  |

Chunks: 72 × 256MB
Hilos:  16 (hardware_concurrency)

## Decisiones de diseño

- **Sin frameworks**: solo stdlib de C++20
- **std::unordered_map** por hilo: O(1) amortizado, sin contención
- **Batches de hilos**: se lanzan N hilos (N = núcleos), se esperan,
  luego el siguiente batch simple y predecible
- **Merge paralelo**: las keys se distribuyen entre hilos para
  sumar frecuencias sin locks

## Lenguaje y herramientas

| Item         | Versión    |
|--------------|------------|
| C++          | C++20      |
| CMake        | 4.1+       |
| IDE          | CLion 2025 |
| SO prueba    | Windows 11 |
| CPU prueba   | 16 hilos   |