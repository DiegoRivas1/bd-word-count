#pragma once
#include <unordered_set>

#include "counter.hpp"

class Merger {
    public:
    FreqMap merge(std::vector<FreqMap>& partial_maps) {
        // Recolectam,os todas las keys únicas
        std::unordered_set<std::string> all_keys;
        for (auto& m : partial_maps)
            for (auto& [w, _] : m)
                all_keys.insert(w);

        // Dividimos los keys en N grupos, un hilo por grupo
        std::vector<std::string> keys(all_keys.begin(), all_keys.end());
        size_t n_threads = std::thread::hardware_concurrency();
        size_t chunk = keys.size() / n_threads + 1;

        std::vector<FreqMap> sub_results(n_threads);
        std::vector<std::thread> threads;

        for (size_t t = 0; t < n_threads; t++) {
            threads.emplace_back([&, t]() {
                size_t start = t * chunk;
                size_t end = std::min(start + chunk, keys.size());
                for (size_t k = start; k < end; k++) {
                    const auto& word = keys[k];
                    uint32_t total = 0;
                    for (auto& m : partial_maps) {
                        auto it = m.find(word);
                        if (it != m.end()) total += it->second;
                    }
                    sub_results[t][word] = total;
                }
            });
        }

        for (auto& t : threads) t.join();

        // Combinamos sub_results
        FreqMap result;
        for (auto& sr : sub_results)
            for (auto& [w, c] : sr)
                result[w] = c;

        return result;
    }
};