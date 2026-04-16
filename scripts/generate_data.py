import random
#cmake-build-debug/ para dar argumentos en clion usamos ../scripts/data/sample.txt
WORDS = [
    "hola", "mundo", "big", "data", "computacion", "ciencia",
    "algoritmo", "paralelo", "hilo", "memoria", "archivo", "texto",
    "palabra", "frecuencia", "conteo", "distribuido", "sistema",
    "proceso", "nodo", "cluster", "hadoop", "spark", "python",
    "codigo", "funcion", "variable", "estructura", "datos", "mapa",
    "hash", "tabla", "indice", "busqueda", "ordenar", "mezcla"
]

TARGET_MB = 0.001 #Genera archivo de 18GB
TARGET_BYTES = TARGET_MB * 1024 * 1024
OUTPUT_FILE = "data/sample.txt"

def generate(path: str, target_bytes: int) -> None:
    written = 0
    words_per_line = 12

    with open(path, "w", encoding="utf-8") as f:
        while written < target_bytes:
            line = " ".join(random.choices(WORDS, k=words_per_line)) + "\n"
            f.write(line)
            written += len(line.encode("utf-8"))

    print(f"Archivo generado: {path} ({written / 1024 / 1024:.2f} MB)")

if __name__ == "__main__":
    import os
    os.makedirs("data", exist_ok=True)
    generate(OUTPUT_FILE, TARGET_BYTES)