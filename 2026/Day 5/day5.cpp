#include <fstream>
#include <iostream>
#include <regex>
#include <set>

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

int main() {

    std::string line;
    std::vector<std::string> tokens;
    size_t pos = 0;

    static const std::regex reAppend (R"(\[(\d+)\])");
    static const std::regex reMul    (R"(\[\*(\d+)\])");
    static const std::regex reDiv    (R"(\[/(\d+)\])");
    static const std::regex reReplace(R"(\[(\d+)->(\d+)\])");
    static const std::regex reOct    (R"(\[oct\])");
    static const std::regex reBksp   (R"(\[bksp\])");
    std::smatch m;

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

    std::set<int> reachable = {0};

    for (int i = 1; i <= 3; i++) {
        auto combinations = getCombinations(tokens, i);
        for (const auto& combination : combinations) {
            int display = 0;

            for (const std::string& str : combination) {
                if (std::regex_match(str, m, reAppend)) {
                    if (display == 0) {
                        display = std::stoull(m[1]);
                    } else {
                        display = std::stoull(std::to_string(display) + m[1].str());
                    }
                } else if (std::regex_match(str, m, reMul)) {
                    display *= std::stoull(m[1]);
                } else if (std::regex_match(str, m, reDiv)) {
                    display /= std::stoull(m[1]);
                } else if (std::regex_match(str, m, reReplace)) {
                    std::string displayDigits = std::to_string(display);
                    std::string digitsToFind = m[1];
                    std::string replacementDigits = m[2];
                    size_t searchPosition = 0;

                    while ((searchPosition = displayDigits.find(digitsToFind, searchPosition)) != std::string::npos) {
                        displayDigits.replace(searchPosition, digitsToFind.size(), replacementDigits);
                        searchPosition += replacementDigits.size();
                    }

                    display = std::stoull(displayDigits);
                } else if (std::regex_match(str, reOct)) {
                    int octal = 0, place = 1;

                    while (display > 0) {
                        octal += (display % 8) * place;
                        display /= 8;
                        place *= 10;
                    }

                    display = octal;
                }
                else if (std::regex_match(str, reBksp)) {
                    display /= 10;
                }
            }

            reachable.insert(display);
        }
    }

    int sum = 0;
    for (int v : reachable) {
        sum += v;
    }
    std::cout << "Part 1: " << sum << "\n";

    return 0;
}