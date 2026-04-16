#include <algorithm>
#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
#include "reader.hpp"
#include "counter.hpp"
#include "merger.hpp"
#include <chrono>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Uso: wordcount <archivo.txt>\n";
        return 1;
    }

    const std::string filepath = argv[1];
    constexpr size_t CHUNK_SIZE = 256 * 1024 * 1024; // 256 MB por chunk 1 * 1024 * 1024 (256 * 1024 * 1024)
    const size_t NUM_THREADS = std::thread::hardware_concurrency();

    std::cout << "Hilos disponibles: " << NUM_THREADS << "\n";

    // Para leer neustros chunks
    ChunkReader reader(filepath, CHUNK_SIZE);

    auto t0 = std::chrono::high_resolution_clock::now();
    auto chunks = reader.read_all();
    auto t1 = std::chrono::high_resolution_clock::now();

    std::cout << "Chunks generados: " << chunks.size() << "\n";

    // Para contar en parlelo
    std::vector<FreqMap> partial_maps(chunks.size());

    std::vector<std::thread> threads;

    size_t i = 0;
    while (i < chunks.size()) {
        // NUM_THREADS de hilos a la vez
        size_t batch_end = std::min(i + NUM_THREADS, chunks.size());
        threads.clear();

        for (size_t j = i; j < batch_end; j++) {
            threads.emplace_back([&, j]() {
                WordCounter counter;
                partial_maps[j] = counter.count(chunks[j].data);
            });
        }

        for (auto& t : threads) t.join();
        i = batch_end;
    }
    auto t2 = std::chrono::high_resolution_clock::now();
    // Unimos los resutlados parciales
    Merger merger;
    FreqMap result = merger.merge(partial_maps);
    auto t3 = std::chrono::high_resolution_clock::now();

    // Las vietne priemras palarbas frefuentes
    std::vector<std::pair<std::string, uint32_t>> sorted(result.begin(), result.end());
    std::sort(sorted.begin(), sorted.end(),
        [](const auto& a, const auto& b){ return a.second > b.second; });

    std::cout << "\nTop 20 palabras:\n";
    for (size_t k = 0; k < std::min<size_t>(20, sorted.size()); k++)
        std::cout << sorted[k].first << ": " << sorted[k].second << "\n";

    std::cout << "\n--- Tiempos ---\n";
    std::cout << "Lectura:     " << std::chrono::duration<double>(t1 - t0).count() << "s\n";
    std::cout << "Conteo:      " << std::chrono::duration<double>(t2 - t1).count() << "s\n";
    std::cout << "Merge:       " << std::chrono::duration<double>(t3 - t2).count() << "s\n";
    std::cout << "Total:       " << std::chrono::duration<double>(t3 - t0).count() << "s\n";

    return 0;
}