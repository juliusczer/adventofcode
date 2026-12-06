#include <fstream>
#include <iostream>
#include <regex>
#include <set>
#include <limits>

static const std::regex reAppend (R"(\[(\d+)\])");
static const std::regex reMul    (R"(\[\*(\d+)\])");
static const std::regex reDiv    (R"(\[/(\d+)\])");
static const std::regex reReplace(R"(\[(\d+)->(\d+)\])");
static const std::regex reOct    (R"(\[oct\])");
static const std::regex reBksp   (R"(\[bksp\])");
std::smatch m;

void backtrack(const std::vector<std::string>& pool, int slots, std::vector<std::string>& current, std::vector<std::vector<std::string>>& results) {
    if (current.size() == static_cast<size_t>(slots)) {
        results.push_back(current);
        return;
    }

    for (size_t i = 0; i < pool.size(); ++i) {
        current.push_back(pool[i]);
        backtrack(pool, slots, current, results);
        current.pop_back();
    }
}

std::vector<std::vector<std::string>> getCombinations(const std::vector<std::string>& pool, int slots) {
    std::vector<std::vector<std::string>> results;
    std::vector<std::string> current;
    if (slots > 0 && !pool.empty()) {
        backtrack(pool, slots, current, results);
    }
    return results;
}

int sumReachable(const std::vector<std::string>& tokens, int maxPresses, size_t maxDigits) {

    std::set<int> reachable = {0};
    std::vector<int> frontier = {0};

    for (int i = 1; i <= maxPresses && !frontier.empty(); i++) {
        std::vector<int> nextFrontier;

        for (int display : frontier) {
            for (const std::string& button : tokens) {
                int newDisplay = display;

                if (std::regex_match(button, m, reAppend)) {
                    if (display == 0) {
                        newDisplay = std::stoull(m[1]);
                    } else {
                        newDisplay = std::stoull(std::to_string(display) + m[1].str());
                    }
                } else if (std::regex_match(button, m, reMul)) {
                    newDisplay = display * std::stoull(m[1]);
                } else if (std::regex_match(button, m, reDiv)) {
                    newDisplay = display / std::stoull(m[1]);
                } else if (std::regex_match(button, m, reReplace)) {
                    std::string displayDigits = std::to_string(display);
                    std::string digitsToFind = m[1];
                    std::string replacementDigits = m[2];
                    size_t searchPosition = 0;

                    while ((searchPosition = displayDigits.find(digitsToFind, searchPosition)) != std::string::npos) {
                        displayDigits.replace(searchPosition, digitsToFind.size(), replacementDigits);
                        searchPosition += replacementDigits.size();
                    }

                    newDisplay = std::stoull(displayDigits);
                } else if (std::regex_match(button, reOct)) {
                    int remaining = display, octal = 0, place = 1;

                    while (remaining > 0) {
                        octal += (remaining % 8) * place;
                        remaining /= 8;
                        place *= 10;
                    }

                    newDisplay = octal;
                } else if (std::regex_match(button, reBksp)) {
                    newDisplay = display / 10;
                }

                bool tooManyDigits = maxDigits > 0 && std::to_string(newDisplay).size() > maxDigits;
                if (tooManyDigits) {
                    newDisplay = display;
                }

                if (reachable.insert(newDisplay).second) {
                    nextFrontier.push_back(newDisplay);
                }
            }
        }

        frontier = nextFrontier;
    }

    int sum = 0;
    for (int value : reachable) {
        sum += value;
    }
    return sum;
}

int main() {

    std::string line;
    std::vector<std::string> tokens;
    size_t pos = 0;
    std::string sequence[3];

    std::ifstream inputFile("input.txt");
    std::getline(inputFile, line);

    while ((pos = line.find(' ')) != std::string::npos) {
        std::string token = line.substr(0, pos);
        if (!token.empty()) {
            tokens.push_back(token);
        }
        line.erase(0, pos + 1);
    }
    if (!line.empty()) {
        tokens.push_back(line);
    }

    std::cout << "Part 1: " << sumReachable(tokens, 3, 0) << std::endl;
    std::cout << "Part 2: " << sumReachable(tokens, std::numeric_limits<int>::max(), 4) << std::endl;

    return 0;
}