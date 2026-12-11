#include <iostream>
#include <fstream>
#include <regex>
#include <vector>

// File Input Regexes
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

    // Open and parse the input file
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

    // Recursively build the result string by taking the beginning portion of the string, 
    // pushing each character of the portion onto a stack, and then popping each character 
    // off the stack to get the portion in reverse order and then append to the end of the
    // current result string.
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

    // Print Part 1
    std::cout << "Part 1: " << result.substr(start - 1, length) << std::endl;


    // Similar to part 1 but only keep track of how long the result string would be and 
    // store a short prefix of it. Each step only reads from near the beginning
    // of the string, so the prefix is all that's needed to reverse each portion.
    const unsigned long long pos       = static_cast<unsigned long long>(start) + 100000000000000 - 1;
    const unsigned long long len2      = static_cast<unsigned long long>(length);
    const unsigned long long targetEnd = pos + len2;

    unsigned long long L = seed.size();
    unsigned long long steps = 0;
    while (L < targetEnd) {
        L += std::min(steps + 1, L - steps);
        ++steps;
    }

    const unsigned long long cap = 2 * steps + 1;

    std::string prefix = seed;
    prefix.reserve(static_cast<std::size_t>(std::min<unsigned long long>(cap, L)));
    std::string answer(static_cast<std::size_t>(len2), '?');

    for (unsigned long long p = pos; p < std::min<unsigned long long>(seed.size(), targetEnd); ++p) {
        answer[p - pos] = seed[p];
    }

    L = seed.size();
    for (unsigned long long k = 0; k < steps; ++k) {
        const unsigned long long chunkLen   = std::min(k + 1, L - k);
        const unsigned long long chunkBegin = L, chunkEnd = L + chunkLen;

        for (unsigned long long j = 0; j < chunkLen && chunkBegin + j < cap; ++j) {
            prefix.push_back(prefix[k + chunkLen - 1 - j]);
        }

        const unsigned long long lo = std::max(chunkBegin, pos);
        const unsigned long long hi = std::min(chunkEnd, targetEnd);
        for (unsigned long long p = lo; p < hi; ++p) {
            answer[p - pos] = prefix[k + chunkLen - 1 - (p - chunkBegin)];
        }

        L = chunkEnd;
    }

    // Print Part 2
    std::cout << "Part 2: " << answer << std::endl;

    return 0;
}