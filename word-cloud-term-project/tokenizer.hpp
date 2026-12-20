#ifndef TOKENIZER_HPP
#define TOKENIZER_HPP

#include <string>
#include <vector>
#include <unordered_set>
#include <fstream>
#include <sstream>
#include <cctype>

// small list of common words we dont want to count, words like "the"
// or "and" show up everywhere and dont really tell us anything about
// what the text is actually about (unlike a word like "algorithm")
//
// the handout mentions like 150 stop words, we just kept a shorter
// list here (around 60) so we didnt spend too much time on this part
inline std::unordered_set<std::string> getStopWords() {
    return {
        "the","a","an","and","or","but","if","then","else","of","to","in",
        "on","for","with","as","by","at","from","is","are","was","were",
        "be","been","being","this","that","these","those","it","its",
        "he","she","they","we","you","i","his","her","their","our","your",
        "not","no","so","do","does","did","can","could","will","would",
        "have","has","had","there","here","what","which","who","when",
        "where","why","how","all","any","each","such","than","too","very"
    };
}


// reads the whole file into one string in one go
// returns false if it couldnt open the file so main() can print
// a proper error instead of the program just crashing randomly
inline bool readFile(const std::string& path, std::string& contentOut) {
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        return false;
    }

    std::ostringstream buffer;
    buffer << in.rdbuf();
    contentOut = buffer.str();
    return true;
}



// turns the raw text into a clean list of words
//
// rules for what counts as a word here:
//  - only letters a-z, everything gets lowercased
//  - numbers and punctuation and spaces just end whatever word we
//    were building, they dont become part of the word
//  - words shorter than minLen get dropped
//  - stop words get dropped too unless keepStopwords is true
inline std::vector<std::string> tokenize(const std::string& text,
                                          int minLen,
                                          bool keepStopwords) {
    std::vector<std::string> tokens;
    std::unordered_set<std::string> stopWords = getStopWords();

    std::string currentWord = "";

    // we go one step PAST the last character on purpose (i <= size
    // not i < size), if we didnt do this the last word in the file
    // would never get added to tokens if the file doesnt end with a
    // space or punctuation. took a while to figure out why that was
    // happening when we first tested it
    for (size_t i = 0; i <= text.size(); i++) {

        bool isLetter = false;
        char c = '\0';
        if (i < text.size()) {
            c = text[i];
            isLetter = std::isalpha((unsigned char)c);
        }

        if (isLetter) {
            currentWord += (char)std::tolower((unsigned char)c);
        } else {
            // hit something that isnt a letter, so the word we were
            // building is finished now (could also be end of text)
            if (!currentWord.empty()) {
                bool longEnough = (int)currentWord.size() >= minLen;
                bool isStopWord = stopWords.count(currentWord) > 0;

                if (longEnough && (keepStopwords || !isStopWord)) {
                    tokens.push_back(currentWord);
                }
                currentWord = "";
            }
        }
    }

    return tokens;
}

#endif
