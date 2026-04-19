//
// Created by DIEGO on 15/04/2026.
//

#ifndef BD_WORD_COUNT_READER_H
#define BD_WORD_COUNT_READER_H

#include <string>
#include <unordered_map>
#include <sstream>
#include <algorithm>
#include <cctype>
using FreqMap = std::unordered_map<std::string, uint32_t>;

class WordCounter {
    public:
        FreqMap count(const std::string& text) {
            FreqMap freq;
            std::istringstream stream(text);
            std::string word;
            while (stream >> word) {
                normalize(word);
                if (!word.empty())
                    freq[word]++;
            }
            return freq;
        }

    private:
        void normalize(std::string& word) {
            // EliminaMOS puntuación y pasamos a minúsculas
            word.erase(std::remove_if(word.begin(), word.end(),
                [](char c){ return !std::isalpha(c); }), word.end());
            std::transform(word.begin(), word.end(),
                word.begin(), ::tolower);
        }
};

#endif //BD_WORD_COUNT_READER_H