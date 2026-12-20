// separate little program that only exists to time the counting
// step for both map backends at a few different sizes, so we have
// actual numbers for the benchmark table in the report
//
// it doesnt read a real file, it just makes up a bunch of fake
// "words" from a small vocabulary repeated randomly. we did try
// downloading a real book from project gutenberg to use as test
// data but the connection got blocked on our end, so we just went
// with made up data instead - for a timing test all that really
// matters is having a realistic mix of common and rare words,
// doesnt need to actually be real english text

#include "wordcloud.hpp"
#include <vector>
#include <string>
#include <random>
#include <iostream>
#include <map>
#include <unordered_map>

std::vector<std::string> makeFakeTokens(int howMany, int vocabularySize, unsigned seed) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> pick(0, vocabularySize - 1);

    std::vector<std::string> tokens;
    tokens.reserve(howMany);
    for (int i = 0; i < howMany; i++) {
        tokens.push_back("word" + std::to_string(pick(rng)));
    }
    return tokens;
}


template <typename MapType>
double timeCounting(const std::vector<std::string>& tokens) {
    WordCloudCore<MapType> core;
    return core.countWords(tokens);
}


int main() {
    std::vector<int> sizes = {10000, 100000, 1000000};

    std::cout << "size,backend,time_ms" << std::endl;

    for (int size : sizes) {
        std::vector<std::string> tokens = makeFakeTokens(size, 2000, 42);

        double mapTime  = timeCounting<std::map<std::string, int>>(tokens);
        double umapTime = timeCounting<std::unordered_map<std::string, int>>(tokens);

        std::cout << size << ",map," << mapTime << std::endl;
        std::cout << size << ",umap," << umapTime << std::endl;
    }

    return 0;
}
