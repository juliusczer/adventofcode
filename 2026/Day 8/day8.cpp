#include <iostream>
#include <fstream>
#include <regex>
#include <vector>

static const std::regex seedRe   (R"(\s*Seed:\s*(\w+)\s*)");
static const std::regex startRe  (R"(\s*Password start:\s*(\d+)\s*)");
static const std::regex lengthRe (R"(\s*Password length:\s*(\d+)\s*)");

int main() {
    std::string seed;
    int start;
    int length;
    std::string result;
    std::smatch m;
    std::string line;
    std::ifstream inputFile("input.txt");
    while(std::getline(inputFile, line)) {
        if (std::regex_match(line, m, seedRe)) {
            seed = m[1];
        } else if (std::regex_match(line, m, startRe)) {
            start = std::stoi(m[1]);
        } else if (std::regex_match(line, m, lengthRe)) {
            length = std::stoi(m[1]);
        }
    }

    result = seed;
    int idx = 0;
    while (result.length() < (start + length)) {
        std::string first = result.substr(idx, idx + 1);
        std::vector<char> stack;
        for (int i = 0; i < first.length(); i++) {
            stack.push_back(first[i]);
        }
        std::string reversed;
        while (!stack.empty()) {
            reversed += stack.back();
            stack.pop_back();
        }
        result = result + reversed;
        idx++;
    }
    std::cout << "Part 1: " << result.substr(start - 1, length) << std::endl;

    return 0;
}