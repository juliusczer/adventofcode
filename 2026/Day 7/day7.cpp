#include <iostream>
#include <fstream>
#include <map>
#include <regex>
#include <vector>

static const std::regex atRe      (R"(\s*(\w+) is at ([+-]?\d+),([+-]?\d+)\s*)");
static const std::regex offsetRe  (R"(\s*(\w+) is ([+-]\d+),([+-]\d+) from (\w+)\s*)");
static const std::regex betweenRe (R"(\s*(\w+) is between (\w+) and (\w+)\s*)");

struct coordinate {
    double x;
    double y;

    void print() {
        std::cout << x << "," << y << std::endl;
    }
};

int main() {

    std::map<std::string, coordinate> map;
    std::vector<std::string> unknown;
    std::smatch m;
    std::string line;
    std::ifstream inputFile("input.txt");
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
            } else if (std::regex_match(line, m, betweenRe)
                    && map.count(m[2].str()) && map.count(m[3].str())) {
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

    auto shovel = map.find("SHOVEL");
    std::cout << "Part 1: ";
    shovel->second.print();
    return 0;
}