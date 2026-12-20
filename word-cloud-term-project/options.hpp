#ifndef OPTIONS_HPP
#define OPTIONS_HPP

#include <string>
#include <unordered_map>
#include <iostream>
#include <cstdlib>

// this just stores our options as text, like options["maxWords"] = "100"
// we don't need them in order or anything so unordered_map is fine here,
// its faster than a normal map for this kind of simple lookup
using OptionMap = std::unordered_map<std::string, std::string>;


// sets up the default values for every option
// if user types a flag on the command line, parseOptions() changes
// that one value later, everything else just stays default
OptionMap getDefaultOptions() {
    OptionMap options;

    options["inputFile"]   = "";           // this one gets set from argv not a flag
    options["output"]      = "cloud.html";
    options["maxWords"]    = "100";
    options["minLen"]      = "3";
    options["minCount"]    = "2";
    options["noStopwords"] = "false";

    options["backend"] = "umap";   // umap means unordered_map, map means std::map

    options["csv"]   = "";     // empty means dont write a csv file
    options["stats"] = "false";

    return options;
}


void printHelp() {
    std::cout << "Usage: wordcloud <file> [options]" << std::endl;
    std::cout << "  -o, --output FILE       output html file (default cloud.html)" << std::endl;
    std::cout << "  -n, --max-words N       how many words to show (default 100)" << std::endl;
    std::cout << "      --min-len N         shortest word kept (default 3)" << std::endl;
    std::cout << "      --min-count N       drop words seen fewer than N times (default 2)" << std::endl;
    std::cout << "      --no-stopwords      keep stop words instead of removing them" << std::endl;
    std::cout << "      --backend map|umap  which map type counts the words (default umap)" << std::endl;
    std::cout << "      --csv FILE          also save word,count as a csv file" << std::endl;
    std::cout << "      --stats             print a short summary after running" << std::endl;
    std::cout << "  -h, --help              show this message" << std::endl;
}


// argc and argv come from main(), we just go through them one by one
// and fill the options map as we go along
//
// some flags like --output need to grab the NEXT item in argv too,
// thats what argv[++i] is doing below
OptionMap parseOptions(int argc, char* argv[]) {

    OptionMap options = getDefaultOptions();

    for (int i = 1; i < argc; i++) {

        std::string arg = argv[i];

        if (arg == "-h" || arg == "--help") {
            printHelp();
            exit(0);
        }
        else if (arg == "-o" || arg == "--output") {
            options["output"] = argv[++i];
        }
        else if (arg == "-n" || arg == "--max-words") {
            options["maxWords"] = argv[++i];
        }
        else if (arg == "--min-len") {
            options["minLen"] = argv[++i];
        }
        else if (arg == "--min-count") {
            options["minCount"] = argv[++i];
        }
        else if (arg == "--no-stopwords") {
            options["noStopwords"] = "true";
        }
        else if (arg == "--backend") {
            options["backend"] = argv[++i];
        }
        else if (arg == "--csv") {
            options["csv"] = argv[++i];
        }
        else if (arg == "--stats") {
            options["stats"] = "true";
        }
        else if (!arg.empty() && arg[0] != '-') {
            // if it doesnt start with a dash it has to be our input file
            options["inputFile"] = arg;
        }
        else {
            // not a flag we know about, and not a plain filename either
            std::cout << "Unknown option: " << arg << std::endl;
            printHelp();
            exit(1);
        }
    }

    return options;
}

#endif
