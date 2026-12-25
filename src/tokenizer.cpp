#include <fstream>
#include <iostream>
#include <string>
#include <stdexcept>

#define INPUT_FILE "hello.txt"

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
    std::string text;
    if (argc == 2) {
        text = read_file(argv[1]);
    } else {
        text = read_file(INPUT_FILE);
    }

    std::cout << text << '\n';
}
