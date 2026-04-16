#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <stdexcept>

struct Chunk {
    std::string data;
};

class ChunkReader {
    public:
        ChunkReader(const std::string& path, size_t chunk_size)
            : path_(path), chunk_size_(chunk_size) {}

        std::vector<Chunk> read_all() {
            std::ifstream file(path_, std::ios::binary);
            if (!file.is_open())
                throw std::runtime_error("No se pudo abrir el archivo: " + path_);

            std::vector<Chunk> chunks;

            while (!file.eof()) {
                Chunk chunk;
                chunk.data.resize(chunk_size_);
                file.read(chunk.data.data(), chunk_size_);
                size_t bytes_read = file.gcount();
                chunk.data.resize(bytes_read);

                // Ajusta,ps a final de la utiam aplaabra completa
                if (!file.eof()) {
                    char c;
                    while (file.get(c) && c != ' ' && c != '\n')
                        chunk.data += c;
                }

                if (!chunk.data.empty())
                    chunks.push_back(std::move(chunk));
            }
            return chunks;
        }

    private:
        std::string path_;
        size_t chunk_size_;
};