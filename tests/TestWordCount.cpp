#include <gtest/gtest.h>
#include "counter.hpp"
#include "merger.hpp"

// --- WordCounter ---

TEST(WordCounter, ConteoBasico) {
    WordCounter counter;
    FreqMap result = counter.count("hola mundo hola big data");

    EXPECT_EQ(result["hola"],  2);
    EXPECT_EQ(result["mundo"], 1);
    EXPECT_EQ(result["big"],   1);
    EXPECT_EQ(result["data"],  1);
    EXPECT_EQ(result.size(),   4);
}

TEST(WordCounter, Normalizacion) {
    WordCounter counter;
    FreqMap result = counter.count("Hola hola HOLA hola,");

    EXPECT_EQ(result["hola"], 4);
    EXPECT_EQ(result.size(),  1);
}

TEST(WordCounter, TextoVacio) {
    WordCounter counter;
    FreqMap result = counter.count("");

    EXPECT_TRUE(result.empty());
}

TEST(WordCounter, SoloPuntuacion) {
    WordCounter counter;
    FreqMap result = counter.count("... --- ,,, !!!");

    EXPECT_TRUE(result.empty());
}

// --- Merger ---

TEST(Merger, MergeBasico) {
    FreqMap m1 = {{"hola", 2}, {"mundo", 1}};
    FreqMap m2 = {{"hola", 3}, {"big",   1}};

    std::vector<FreqMap> maps = {m1, m2};
    Merger merger;
    FreqMap result = merger.merge(maps);

    EXPECT_EQ(result["hola"],  5);
    EXPECT_EQ(result["mundo"], 1);
    EXPECT_EQ(result["big"],   1);
}

TEST(Merger, MergeMapaVacio) {
    FreqMap m1 = {{"hola", 2}};
    FreqMap m2 = {};

    std::vector<FreqMap> maps = {m1, m2};
    Merger merger;
    FreqMap result = merger.merge(maps);

    EXPECT_EQ(result["hola"], 2);
    EXPECT_EQ(result.size(),  1);
}

TEST(Merger, MergeUnSoloMapa) {
    FreqMap m1 = {{"big", 5}, {"data", 3}};
    std::vector<FreqMap> maps = {m1};
    Merger merger;
    FreqMap result = merger.merge(maps);

    EXPECT_EQ(result["big"],  5);
    EXPECT_EQ(result["data"], 3);
}