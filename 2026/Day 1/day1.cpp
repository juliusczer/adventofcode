#include <iostream>
#include <fstream>
#include <map>

/**
 * @brief Comparison function for sorting map of 
 * list number to count in descending order.
 * 
 * @param a list number reference
 * @param b count number reference
 * @return true 
 * @return false 
 */
bool cmp(std::pair<int, int>& a, std::pair<int, int>& b) { 
    return a.second > b.second; 
}

/**
 * @brief Comparison function for sorting map of 
 * list number to count in ascending order.
 * 
 * @param a list number reference
 * @param b count number reference
 * @return true 
 * @return false 
 */
bool lestCommonCmp(std::pair<int, int>& a, std::pair<int, int>& b) { 
    return a.second < b.second; 
} 

int main() {

    // Open text file containing the list of numbers from AOC
    std::ifstream listFile("list.txt");

    int list[10000]; // 10000 integers should be enough for this
    int first = 0;   // Part 1: most frequent integer, Part 2: least frequent integer
    int second = 0;  // Part 1: second most frequent integer, Part 2: second least frequent integer
    int third = 0;   // Part 1: third most frequent integer, Part 2: third least frequent integer
    int result = 0;  // Product of first, second, and third to get the AOC answers

    // Iterate through ever line of the file to populate the integer array
    int index = 0;
    while (!listFile.eof()) {
        listFile >> list[index];
        index++;
    }

    // Create a mapping of every integer to its count in the file
    std::map<int, int> map;
    for (int i = 0; i < index; i++) {
        ++map[list[i]];
    }

    // Convert to vector for sorting
    std::vector<std::pair<int, int>> vec;
    for (auto& i : map) {
        vec.push_back(i);
    }

    // Sort by count descending for part 1
    std::sort(vec.begin(), vec.end(), cmp);

    first = vec[0].first;
    second = vec[1].first;
    third = vec[2].first;

    result = first * second * third;

    std::cout << "Day 1 Part 1: " << result << std::endl;

    // Sort by count ascending for part 2
    std::sort(vec.begin(), vec.end(), lestCommonCmp);

    first = vec[0].first;
    second = vec[1].first;
    third = vec[2].first;

    result = first * second * third;

    std::cout << "Day 1 Part 2: " << result << std::endl;

    return 0;
}