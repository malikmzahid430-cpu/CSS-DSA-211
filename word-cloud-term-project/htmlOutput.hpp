#ifndef HTML_OUTPUT_HPP
#define HTML_OUTPUT_HPP

#include <vector>
#include <string>
#include <fstream>
#include <cmath>
#include "wordcloud.hpp"

// turns a words count into a font size between fontMin and fontMax
// using a square root curve instead of just a straight line
//
// why sqrt - word counts in real text usually follow zipfs law,
// meaning the most common word can be like 10x more frequent than
// the 10th most common one. if we just scaled font size in a
// straight line, one word would end up huge and basically every
// other word would shrink down to the smallest size possible.
// taking the square root spreads things out more evenly so more
// words actually end up readable in the cloud
inline int fontSizeFor(int count, int minCount, int maxCount,
                       int fontMin, int fontMax) {
    if (maxCount == minCount) {
        // every word has the exact same count (edge case), so just
        // use the middle size for all of them
        return (fontMin + fontMax) / 2;
    }

    double g    = std::sqrt((double)count);
    double gMin = std::sqrt((double)minCount);
    double gMax = std::sqrt((double)maxCount);

    double t = (g - gMin) / (gMax - gMin);
    return fontMin + (int)(t * (fontMax - fontMin));
}


// picks a color just based on where a word falls in the ranking,
// top third = darkest, middle third = medium, rest = lightest
//
// this is basically the simple version of the "color by frequency
// band" idea from the handout, just one fixed set of 3 blues
inline std::string colorFor(int rank, int totalWords) {
    double position = (double)rank / (double)totalWords;   // 0.0 means top word

    if (position < 0.33) return "#1b4f72";   // dark blue
    if (position < 0.66) return "#2874a6";   // medium blue
    return "#7fb3d5";                        // light blue
}


// escapes the few characters that arent safe to put directly into
// html text. probably wont matter for normal english words but if
// the input had something weird like "A&B" in it, this stops it
// from breaking the page
inline std::string escapeHtml(const std::string& text) {
    std::string result;
    for (char c : text) {
        if (c == '&')      result += "&amp;";
        else if (c == '<') result += "&lt;";
        else if (c == '>') result += "&gt;";
        else if (c == '"') result += "&quot;";
        else                result += c;
    }
    return result;
}


// writes the finished word cloud as one plain html file
// each word becomes its own span with font size and color set
// directly on it, sitting inside a flex-wrap div so the browser
// does all the actual layout work for us
inline void writeHtml(const std::string& path,
                       const std::vector<WordCount>& words,
                       const std::string& sourceName) {
    std::ofstream out(path);

    // words list is already sorted biggest count first (see
    // topWords), so front/back give us max/min, no extra sorting
    int minCount = words.back().count;
    int maxCount = words.front().count;

    out << "<!DOCTYPE html>" << std::endl;
    out << "<html><head><meta charset=\"utf-8\">" << std::endl;
    out << "<title>Word cloud: " << escapeHtml(sourceName) << "</title>" << std::endl;
    out << "<style>" << std::endl;
    out << "body  { font-family: Georgia, serif; background: #fafafa; }" << std::endl;
    out << ".cloud { display: flex; flex-wrap: wrap; justify-content: center;" << std::endl;
    out << "         align-items: center; gap: 6px 14px; max-width: 1000px;" << std::endl;
    out << "         margin: 40px auto; }" << std::endl;
    out << ".cloud span { line-height: 1; }" << std::endl;
    out << "</style></head><body>" << std::endl;
    out << "<div class=\"cloud\">" << std::endl;

    for (size_t i = 0; i < words.size(); i++) {
        int size = fontSizeFor(words[i].count, minCount, maxCount, 12, 60);
        std::string color = colorFor((int)i, (int)words.size());
        std::string word  = escapeHtml(words[i].word);

        out << "<span style=\"font-size:" << size << "px;color:" << color
            << "\" title=\"" << word << ": " << words[i].count << "\">"
            << word << "</span>" << std::endl;
    }

    out << "</div></body></html>" << std::endl;
}

#endif
