#include <fstream>
#include <iostream>
#include <regex>
#include <set>
#include <limits>

// Regular Expression Constants
static const std::regex reAppend (R"(\[(\d+)\])");
static const std::regex reMul    (R"(\[\*(\d+)\])");
static const std::regex reDiv    (R"(\[/(\d+)\])");
static const std::regex reReplace(R"(\[(\d+)->(\d+)\])");
static const std::regex reOct    (R"(\[oct\])");
static const std::regex reBksp   (R"(\[bksp\])");
std::smatch m;

/**
 * @brief Recursively builds every ordered sequence of slots elements from the pool.
 * 
 * @param pool all possible button tokens
 * @param slots maximum number of button press tokens that can be contained in a sequence
 * @param current buffer holding the partial sequence being built.
 * @param results every completed sequence
 */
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

/**
 * @brief Returns every ordered sequence of slots elements from pool, with repetition.
 * 
 * @param pool pool of elements to choose from
 * @param slots the length of each sequence
 * @return std::vector<std::vector<std::string>> 
 */
std::vector<std::vector<std::string>> getCombinations(const std::vector<std::string>& pool, int slots) {
    std::vector<std::vector<std::string>> results;
    std::vector<std::string> current;
    if (slots > 0 && !pool.empty()) {
        backtrack(pool, slots, current, results);
    }
    return results;
}

/**
 * @brief Finds every distinct value the microwave can display and returns their sum.
 * 
 * @param tokens the button sequence
 * @param maxPresses the maximum number of button presses
 * @param maxDigits the maximum number of digits generated from each sequence
 * @return int 
 */
int sumReachable(const std::vector<std::string>& tokens, int maxPresses, size_t maxDigits) {

    std::set<int> reachable = {0};    // Set of all values reached
    std::vector<int> frontier = {0};  // Set of all values reached on the most recent pass

    for (int i = 1; i <= maxPresses && !frontier.empty(); i++) {
        std::vector<int> nextFrontier;

        for (int display : frontier) {
            for (const std::string& button : tokens) {
                int newDisplay = display;

                if (std::regex_match(button, m, reAppend)) { // [A]
                    if (display == 0) {
                        newDisplay = std::stoull(m[1]);
                    } else {
                        newDisplay = std::stoull(std::to_string(display) + m[1].str());
                    }
                } else if (std::regex_match(button, m, reMul)) { // [*A]
                    newDisplay = display * std::stoull(m[1]);
                } else if (std::regex_match(button, m, reDiv)) { // [/A]
                    newDisplay = display / std::stoull(m[1]);
                } else if (std::regex_match(button, m, reReplace)) { // [A->B]
                    std::string displayDigits = std::to_string(display);
                    std::string digitsToFind = m[1];
                    std::string replacementDigits = m[2];
                    size_t searchPosition = 0;

                    while ((searchPosition = displayDigits.find(digitsToFind, searchPosition)) != std::string::npos) {
                        displayDigits.replace(searchPosition, digitsToFind.size(), replacementDigits);
                        searchPosition += replacementDigits.size();
                    }

                    newDisplay = std::stoull(displayDigits);
                } else if (std::regex_match(button, reOct)) { // [oct]
                    int remaining = display, octal = 0, place = 1;

                    while (remaining > 0) {
                        octal += (remaining % 8) * place;
                        remaining /= 8;
                        place *= 10;
                    }

                    newDisplay = octal;
                } else if (std::regex_match(button, reBksp)) { // [bksp]
                    newDisplay = display / 10;
                }

                // Enforce max digit limit
                bool tooManyDigits = maxDigits > 0 && std::to_string(newDisplay).size() > maxDigits;
                if (tooManyDigits) {
                    newDisplay = display;
                }

                // Only expand values that have not bee reached before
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

    // Open and read the input file
    std::ifstream inputFile("input.txt");
    std::getline(inputFile, line);

    // Split the line into tokens, 1 for each button press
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

    // Part 1 - Up to 3 buttons for each sequence, no limit on digits
    std::cout << "Part 1: " << sumReachable(tokens, 3, 0) << std::endl;

    // Part 2 - No limit on buttons, up to 4 digits in output for each sequence
    std::cout << "Part 2: " << sumReachable(tokens, std::numeric_limits<int>::max(), 4) << std::endl;

    return 0;
}