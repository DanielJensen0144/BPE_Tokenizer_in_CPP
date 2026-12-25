#include <fstream>
#include <iostream>
#include <string>
#include <stdexcept>
#include <map>
#include <tuple>
#include <vector>

#define TRAIN_CORPUS "../data/train.txt"
#define TEST_CORPUS "../data/test.txt"
#define NUM_MERGES 100

// utils

class PairCounter {
public:
    std::map<std::tuple<uint16_t, uint16_t>, uint32_t> pair_counts;
    std::tuple<uint16_t, uint16_t> most_frequent_pair;
    uint32_t most_frequent_count = 0;
    void add_count(const std::tuple<uint16_t, uint16_t>& pair) {
        if (!has_pair_(pair)) {
            pair_counts[pair] = 1;
        } else {
            pair_counts[pair] += 1;
        }

        // update most frequent pair
        if (pair_counts[pair] > most_frequent_count) {
            most_frequent_pair = pair;
            most_frequent_count = pair_counts[pair];
        }
    }
private:
    bool has_pair_(const std::tuple<uint16_t, uint16_t>& pair) {
        return !(pair_counts.find(pair) == pair_counts.end());
    }
};

// Byte Pair Encoding Tokenizer
class BPETokenizer {
public:
    std::map<uint16_t, std::string> vocab;
    std::vector<std::tuple<uint16_t, uint16_t>> merges;

    BPETokenizer(void) {
        std::cout << "Initializing tokenizer...\n";
        for (uint16_t i=0; i < 256; ++i) {
            vocab[i] = static_cast<char>(i);
        }
    }

    void fit(const std::string& text, uint16_t num_merges) {
        std::vector<uint16_t> tokens = get_bytes_(text);
        PairCounter pairs;
        std::tuple<uint16_t, uint16_t> pair;
        uint16_t label;
        for (uint16_t i=0; i < num_merges; ++i) {
            label = 256 + i;
            pairs = get_pairs_(tokens);

            // find most frequent pair
            pair = pairs.most_frequent_pair;

            // merge
            merge_(tokens, pair, label);

            // add vocabulary and merges
            merges.push_back(pair);
            vocab[label] = vocab[std::get<0>(pair)] + vocab[std::get<1>(pair)];
        }
    }
    std::vector<uint16_t> encode(const std::string& text) {
        std::vector<uint16_t> tokens = get_bytes_(text);
        uint16_t label;
        std::tuple<uint16_t, uint16_t> merge;
        for (uint16_t i=0; i < merges.size(); ++i) {
            label = 256 + i;
            merge = merges[i];
            merge_(tokens, merge, label);
        }
        return tokens;
    }
    std::string decode(const std::vector<uint16_t>& tokens) {
        std::string decoded;
        for (uint16_t t : tokens) decoded += vocab[t];
        return decoded;
    }

private:
    std::vector<uint16_t> get_bytes_(const std::string& text) {
        std::vector<uint16_t> bytes;
        for (unsigned char c : text) {
            bytes.push_back(static_cast<uint16_t>(c));
        }
        return bytes;
    }

    PairCounter get_pairs_(const std::vector<uint16_t>& tokens) {
        uint32_t n_tokens = tokens.size();
        PairCounter counter;

        std::tuple<uint16_t, uint16_t> pair;
        for (uint32_t i=0; i < n_tokens-1; ++i) {
            pair = {tokens[i], tokens[i+1]};
            counter.add_count(pair);
        }

        return counter;
    }

    void merge_(std::vector<uint16_t>& tokens,
                const std::tuple<uint16_t, uint16_t>& pair,
                const uint16_t label) {
        uint16_t left = std::get<0>(pair);
        uint16_t right = std::get<1>(pair);
        uint32_t n_tokens = tokens.size();

        std::vector<uint16_t> new_tokens;
        uint32_t i = 0;
        while (i < n_tokens) {
            if (i < n_tokens - 1 && tokens[i] == left && tokens[i+1] == right) {
                new_tokens.push_back(label);
                i += 2;
            } else {
                new_tokens.push_back(tokens[i]);
                i += 1;
            }
        }
        tokens = new_tokens;
    }
};

std::string read_file(const std::string& path) {
    std::ifstream f(path);

    if (!f) {
        throw std::runtime_error("Error: Couldn't open " + path);
    }

    std::string text;
    std::string line;
    while (std::getline(f, line)) {
        text += line + '\n';
    }
    text.pop_back();
    f.close();
    return text;
}

int main(int argc, char** argv) {
    std::string train, test;
    uint16_t num_merges;
    if (argc == 4) {
        train = read_file(argv[1]);
        test = read_file(argv[2]);
        num_merges = std::stoi(argv[3]);
    } else {
        train = read_file(TRAIN_CORPUS);
        test = read_file(TEST_CORPUS);
        num_merges = NUM_MERGES;
    }

    BPETokenizer tokenizer;

    tokenizer.fit(train, num_merges);

    std::vector<uint16_t> encoded = tokenizer.encode(test);
    for (uint16_t t : encoded) std::cout << t << ' ';
    std::cout << '\n';

    std::string decoded = tokenizer.decode(encoded);
    std::cout << decoded << '\n';
}
