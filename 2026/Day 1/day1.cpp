#include <iostream>
#include <fstream>
#include <map>

bool cmp(std::pair<int, int>& a, std::pair<int, int>& b) { 
    return a.second > b.second; 
}

bool lestCommonCmp(std::pair<int, int>& a, std::pair<int, int>& b) { 
    return a.second < b.second; 
} 

int main() {
    std::ifstream listFile("list.txt");

    int list[10000];
    int first = 0;
    int second = 0;
    int third = 0;
    int result = 0;

    int index = 0;
    while (!listFile.eof()) {
        listFile >> list[index];
        index++;
    }

    std::map<int, int> map;

    for (int i = 0; i < index; i++) {
        ++map[list[i]];
    }

    std::vector<std::pair<int, int>> vec;

    for (auto& i : map) {
        vec.push_back(i);
    }

    std::sort(vec.begin(), vec.end(), cmp);

    first = vec[0].first;
    second = vec[1].first;
    third = vec[2].first;

    result = first * second * third;

    std::cout << "Day 1 Part 1: " << result << std::endl;

    std::sort(vec.begin(), vec.end(), lestCommonCmp);

    first = vec[0].first;
    second = vec[1].first;
    third = vec[2].first;

    result = first * second * third;

    std::cout << "Day 1 Part 2: " << result << std::endl;

    return 0;
}