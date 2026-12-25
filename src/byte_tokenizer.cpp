#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <vector>
#include <map>

class ByteTokenizer {
public:
    std::map<uint16_t, std::string> vocab;
    std::vector<uint16_t> encode(const std::string& text) {
        std::vector<uint16_t> bytes;
        for (unsigned char c : text) bytes.push_back(static_cast<uint16_t>(c));
        return bytes;
    }
    std::string decode(std::vector<uint16_t>& tokens);
    ByteTokenizer(void) {
        // std::cout << "Initializing tokenizer...\n";
        for (uint16_t i=0; i < 256; ++i) {
            vocab[i] = static_cast<char>(i);
        }
    }
};

std::string ByteTokenizer::decode(std::vector<uint16_t>& tokens) {
    std::string text = "";
    for (uint16_t t : tokens) text += vocab[t];
    return text;
}

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: ./tokenizer input.txt\n";
        return 1;
    }

    std::string path = argv[1];
    std::ifstream f(path);
    if (!f) {
        std::cerr << "Couldn't open " << path << '\n';
        return 1;
    }
    std::string text;
    std::string line;
    while (std::getline(f, line)) {
        text += line + '\n';
    }
    text.pop_back();
    f.close();

    ByteTokenizer tokenizer;

    std::vector<uint16_t> encoded = tokenizer.encode(text);
    std::cout << "Encoded: ";
    for (uint16_t t : encoded) std::cout << t << ' ';
    std::cout << '\n';

    std::string decoded = tokenizer.decode(encoded);
    std::cout << "Decoded: " << decoded << '\n';
}
