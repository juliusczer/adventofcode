#include <iostream>
#include <fstream>
#include <map>
#include <regex>
#include <vector>
#include <algorithm>
#include <iomanip>

// Sentence structure regexes 
static const std::regex atRe      (R"(\s*(\w+) is at ([+-]?\d+),([+-]?\d+)\s*)");
static const std::regex offsetRe  (R"(\s*(\w+) is ([+-]\d+),([+-]\d+) from (\w+)\s*)");
static const std::regex betweenRe (R"(\s*(\w+) is between (\w+) and (\w+)\s*)");

// Coordinate structure
struct coordinate {
    double x;
    double y;

    void print() {
        std::cout << x << "," << y << std::endl;
    }
};

// Equation structure, a mapping of terms and a resulting coordinate
struct equation {
    std::map<std::string, double> terms;
    coordinate result = {0, 0};
};

// Target equation = target equation - factor * source equation
// Used to eliminate a coordinate from a tagret to narrow down the search for part 2
/**
 * @brief Target equation = target equation - factor * source equation
 *        Used to eliminate a coordinate from a tagret to narrow down the search for part 2
 * 
 * @param target 
 * @param source 
 * @param factor 
 */
void subtract(equation& target, const equation& source, double factor) {
    for (const auto& [name, c] : source.terms) {
        double& term = target.terms[name];
        term -= factor * c;
        if (std::abs(term) < 1e-9) target.terms.erase(name);
    }
    target.result.x -= factor * source.result.x;
    target.result.y -= factor * source.result.y;
}

/**
 * @brief Orders terms by absoloute value
 * 
 * @param a 
 * @param b 
 * @return true 
 * @return false 
 */
bool smallerMagnitude(const std::pair<const std::string, double>& a, const std::pair<const std::string, double>& b) {
    return std::abs(a.second) < std::abs(b.second);
}

int main() {

    std::map<std::string, coordinate> map;
    std::vector<std::string> unknown;
    std::smatch m;
    std::string line;

    // Open and read the input file
    std::ifstream inputFile("input.txt");

    // Iterate through the file and store all trivial coordinate mappings on the first pass.
    while (std::getline(inputFile, line)) {
        if (std::regex_match(line, m, atRe)) {
            coordinate coord;
            coord.x = std::stod(m[2]);
            coord.y = std::stod(m[3]);
            map[m[1].str()] = coord;
        } else if (std::regex_match(line, m, offsetRe)) {
            if (map.count(m[4].str())) {
                coordinate refCoord;
                refCoord.x = map[m[4].str()].x;
                refCoord.y = map[m[4].str()].y;

                coordinate newCoord;
                newCoord.x = refCoord.x + std::stod(m[2]);
                newCoord.y = refCoord.y + std::stod(m[3]);
                map[m[1].str()] = newCoord;
            } else {
                unknown.push_back(line);
            }
        } else if (std::regex_match(line, m, betweenRe)) {
            if (map.count(m[2].str()) && map.count(m[3].str())) {
                coordinate coord;
                coord.x = ( map[m[2].str()].x + map[m[3].str()].x ) / 2;
                coord.y = ( map[m[2].str()].y + map[m[3].str()].y ) / 2;
                map[m[1].str()] = coord;
            } else {
                unknown.push_back(line);
            }
        }
    }

    // Pass back through the remaining unknown strings with newly mapped references from first pass.
    // Iteratively do this until progress plateaus. 
    bool progress = true;
    while (progress) {
        progress = false;
        std::vector<std::string> stillUnknown;

        for (const auto& line : unknown) {
            if (std::regex_match(line, m, offsetRe) && map.count(m[4].str())) {
                coordinate newCoord;
                newCoord.x = map[m[4].str()].x + std::stod(m[2]);
                newCoord.y = map[m[4].str()].y + std::stod(m[3]);
                map[m[1].str()] = newCoord;
                progress = true;
            } else if (std::regex_match(line, m, betweenRe) && map.count(m[2].str()) && map.count(m[3].str())) {
                coordinate coord;
                coord.x = ( map[m[2].str()].x + map[m[3].str()].x ) / 2;
                coord.y = ( map[m[2].str()].y + map[m[3].str()].y ) / 2;
                map[m[1].str()] = coord;
                progress = true;
            } else {
                stillUnknown.push_back(line);
            }
        }
        unknown = stillUnknown;
    }

    // Part 1 - print the coodinate for SHOVEL
    auto shovel = map.find("SHOVEL");
    std::cout << "Part 1: ";
    shovel->second.print();

    // Iteratively calculate remaining unsolved strings to find remaining coordinates
    std::map<std::string, equation> pivots;
    for (const auto& line : unknown) {
        // Convert the line into an equation
        equation eq;
        if (std::regex_match(line, m, offsetRe)) {         // "B is +/-X, +/-Y from A" --> B - A = (+/-X, +/-Y)
            eq.terms[m[1].str()] += 1;
            eq.terms[m[4].str()] -= 1;
            eq.result = {std::stod(m[2]), std::stod(m[3])};
        } else if (std::regex_match(line, m, betweenRe)) { // "A is between B and C" --> 2A - B - C = (0, 0)
            eq.terms[m[1].str()] += 2;
            eq.terms[m[2].str()] -= 1;
            eq.terms[m[3].str()] -= 1;
        }

        // Substitute known coordinates
        const auto original = eq.terms;
        for (const auto& [name, c] : original) {
            if (map.count(name)) {
                // Known point - move its value to the right-hand side of the equation.
                eq.result.x -= c * map[name].x;
                eq.result.y -= c * map[name].y;
                eq.terms.erase(name);
            } else if (pivots.count(name)) {
                // Eliminate if already solved
                subtract(eq, pivots[name], eq.terms[name]);
            }
        }

        // Select the remaining point to solve for
        auto best = std::max_element(eq.terms.begin(), eq.terms.end(), smallerMagnitude);

        // Scale the equation so that point's coefficient is 1.
        const std::string pivot = best->first;
        const double scale = best->second;
        for (auto& term : eq.terms) term.second /= scale;
        eq.result.x /= scale;
        eq.result.y /= scale;

        // Eliminate the new pivot from all earlier equations.
        for (auto& [name, other] : pivots) {
            if (other.terms.count(pivot)) { 
                subtract(other, eq, other.terms[pivot]);
            }
        }
        pivots[pivot] = eq;
    }

    for (const auto& [name, eq] : pivots) {
        if (eq.terms.size() == 1) {
            map[name] = eq.result;
        }
    }

    // Part 2 - print the coordinate for X
    auto X = map.find("X");
    std::cout << "Part 2: ";
    X->second.print();
    
    return 0;
}