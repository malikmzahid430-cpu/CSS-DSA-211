# Word Cloud Generator

This is our DSA term project (Option A). It reads a text file, counts how
often each word shows up using both `std::map` and `std::unordered_map`,
and makes an HTML word cloud out of it - bigger word = showed up more.

## How to build it

### Visual Studio

Open `WordCloud.sln` and hit Build -> Build Solution. There's two projects
in it:

- **WordCloud** -> builds to `bin/Debug/WordCloud.exe`
- **Benchmark** -> builds to `bin/Debug/Benchmark.exe`

### If you just want to use g++

```
g++ -std=c++17 -O2 -o wordcloud main.cpp
g++ -std=c++17 -O2 -o benchmark benchmark.cpp
```

## How to use it

```
wordcloud <file> [options]

  -o, --output FILE       output html file (default cloud.html)
  -n, --max-words N       how many words to show (default 100)
      --min-len N         shortest word kept (default 3)
      --min-count N       drop words seen fewer than N times (default 2)
      --no-stopwords      keep stop words instead of removing them
      --backend map|umap  which map type counts the words (default umap)
      --csv FILE          also save word,count as a csv file
      --stats             print a short summary after running
  -h, --help              show this message
```

Example run:

```
wordcloud testing.txt --stats --backend map --csv words.csv
```

That reads `testing.txt`, counts the words with `std::map`, and writes out
`cloud.html` + `words.csv`. With `--stats` it also prints a quick summary
in the console (how many tokens kept, distinct words, top 5, and timing).

## Benchmark program

`benchmark.cpp` is a separate little program, its only job is to time
`std::map` vs `std::unordered_map` on made up data at 3 sizes (10k, 100k,
1 million words) and print the results so we could compare them.

```
benchmark
```

## What each file does

| File             | What it does                                              |
|------------------|------------------------------------------------------------|
| `options.hpp`    | reads the command line flags into a map                    |
| `tokenizer.hpp`  | opens the file and splits the text into clean word tokens  |
| `wordcloud.hpp`  | the actual counting + ranking logic (WordCloudCore class)   |
| `htmlOutput.hpp` | builds the html page from the counted words                |
| `main.cpp`       | ties everything above together, this is where main() lives |
| `benchmark.cpp`  | separate program just for timing map vs unordered_map       |
| `testing.txt`    | a text file we used to test the program while building it  |

## A few notes

- `--backend` is what switches between `std::map` and `std::unordered_map`
  at runtime, check the report for why we picked each map where we did
  and what the actual benchmark numbers looked like.
- We could not complete the whole handout, so we skipped these parts:
  - full ~150 word stop-word list -> used a shorter ~60 word list instead.
  - the linked-list-based storage schemes from the toolkit.
  - a GUI / live cloud.
  - a real color gradient -> used 3 fixed color bands by rank instead.
  - automated unit tests.

Full writeup (design, complexity, benchmark results, testing, limitations)
is in `Word_Cloud_Project_Report.docx`.
