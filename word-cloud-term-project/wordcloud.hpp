#ifndef WORDCLOUD_HPP
#define WORDCLOUD_HPP

#include <vector>
#include <string>
#include <map>
#include <chrono>

// one word ready to be drawn, just its text and how many times it
// showed up in the file
struct WordCount {
    std::string word;
    int count;
};


// all the counting and ranking stuff happens in this one class.
// its a template on MapType so the SAME code works no matter if we
// give it std::map<string,int> or std::unordered_map<string,int> -
// the class itself has no idea which one it got
//
// main.cpp is the one who actually decides which version to use,
// based on the --backend map / --backend umap flag
template <typename MapType>
class WordCloudCore {
public:

    // goes through every token and counts it
    // also returns how long this took in milliseconds so we can
    // show it with --stats, and reuse this same function later
    // for the benchmark program too
    double countWords(const std::vector<std::string>& tokens) {
        auto start = std::chrono::high_resolution_clock::now();

        for (const std::string& word : tokens) {
            frequency[word]++;    // if word wasnt seen before, map makes it 0 first then adds 1
        }

        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> elapsed = end - start;
        return elapsed.count();
    }


    int distinctWordCount() const {
        return (int)frequency.size();
    }


    // picks out the top maxWords words, but only ones that showed
    // up at least minCount times
    //
    // trick here - we make a SECOND map, this time the count itself
    // is the key: std::map<int, vector<string>, greater<int>>
    // a std::map always keeps its keys sorted so just looping
    // through it from begin() gives us the biggest counts first,
    // which is exactly the order we need for "top words"
    //
    // unordered_map cant do this part, it doesnt know which key is
    // bigger than which, so this step has to use the ordered map
    std::vector<WordCount> topWords(int maxWords, int minCount) {
        std::map<int, std::vector<std::string>, std::greater<int>> byCount;

        for (const auto& entry : frequency) {
            const std::string& word = entry.first;
            int count = entry.second;
            if (count >= minCount) {
                byCount[count].push_back(word);
            }
        }

        std::vector<WordCount> result;
        for (const auto& entry : byCount) {
            int count = entry.first;
            for (const std::string& word : entry.second) {
                if ((int)result.size() >= maxWords) {
                    return result;   // we have enough words already, stop here
                }
                result.push_back(WordCount{word, count});
            }
        }
        return result;
    }

private:
    // word -> how many times it showed up
    // this is the only thing that changes type depending on --backend
    MapType frequency;
};

#endif
