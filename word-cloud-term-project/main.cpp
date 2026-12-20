#include "options.hpp"
#include "tokenizer.hpp"
#include "wordcloud.hpp"
#include "htmlOutput.hpp"

#include <iostream>
#include <fstream>
#include <map>
#include <unordered_map>

// saves word,count pairs as a csv file sorted alphabetically
//
// we copy everything into a plain std::map here on purpose, a map
// keeps its keys sorted automatically so just looping through it
// gives us an alphabetical csv for free, no need to sort anything
// ourselves
void writeCsv(const std::string& path, const std::vector<WordCount>& words) {
    std::map<std::string, int> alphabetical;
    for (const WordCount& w : words) {
        alphabetical[w.word] = w.count;
    }

    std::ofstream out(path);
    out << "word,count" << std::endl;
    for (const auto& entry : alphabetical) {
        out << entry.first << "," << entry.second << std::endl;
    }
}


int main(int argc, char* argv[]) {

    OptionMap options = parseOptions(argc, argv);

    if (options["inputFile"].empty()) {
        std::cout << "Error: no input file given." << std::endl;
        printHelp();
        return 1;
    }

    // --- step 1, read the file ---
    std::string text;
    if (!readFile(options["inputFile"], text)) {
        std::cout << "Error: could not open file \"" << options["inputFile"] << "\"" << std::endl;
        return 1;
    }
    if (text.empty()) {
        std::cout << "Error: file \"" << options["inputFile"] << "\" is empty." << std::endl;
        return 1;
    }

    // --- step 2, tokenize ---
    int minLen = std::stoi(options["minLen"]);
    bool keepStopwords = (options["noStopwords"] == "true");
    std::vector<std::string> tokens = tokenize(text, minLen, keepStopwords);

    if (tokens.empty()) {
        // can happen if the file is tiny and everything got filtered out
        std::cout << "Error: no usable words found after filtering." << std::endl;
        return 1;
    }

    // --- step 3, count the words using whichever backend was picked ---
    int minCount = std::stoi(options["minCount"]);
    int maxWords = std::stoi(options["maxWords"]);

    std::vector<WordCount> topWords;
    double countTimeMs = 0.0;
    int distinctWords = 0;

    // the map TYPE has to be picked at compile time in c++, so we
    // cant just do something like WordCloudCore<options["backend"]>
    // instead both versions already exist and this if/else just
    // decides at runtime which ONE we actually use, this is what
    // the handout means by --backend map and --backend umap
    // running "the same code"
    if (options["backend"] == "map") {
        WordCloudCore<std::map<std::string, int>> core;
        countTimeMs   = core.countWords(tokens);
        distinctWords = core.distinctWordCount();
        topWords      = core.topWords(maxWords, minCount);
    } else {
        WordCloudCore<std::unordered_map<std::string, int>> core;
        countTimeMs   = core.countWords(tokens);
        distinctWords = core.distinctWordCount();
        topWords      = core.topWords(maxWords, minCount);
    }

    if (topWords.empty()) {
        // every word got filtered out by --min-count, nothing left to show
        std::cout << "Error: no words left after applying --min-count." << std::endl;
        return 1;
    }

    // --- step 4, write the output files ---
    writeHtml(options["output"], topWords, options["inputFile"]);

    if (!options["csv"].empty()) {
        writeCsv(options["csv"], topWords);
    }

    // --- step 5, optional stats printout ---
    if (options["stats"] == "true") {
        std::cout << "Source:         " << options["inputFile"] << std::endl;
        std::cout << "Tokens kept:    " << tokens.size() << std::endl;
        std::cout << "Distinct words: " << distinctWords << std::endl;

        std::cout << "Top 5:          ";
        int howMany = (int)topWords.size() < 5 ? (int)topWords.size() : 5;
        for (int i = 0; i < howMany; i++) {
            std::cout << topWords[i].word << " " << topWords[i].count;
            if (i < howMany - 1) std::cout << " | ";
        }
        std::cout << std::endl;

        std::cout << "Timing:         backend=" << options["backend"]
                   << "  count=" << countTimeMs << " ms" << std::endl;
    }

    std::cout << "Wrote " << topWords.size() << " words to " << options["output"] << std::endl;
    return 0;
}
