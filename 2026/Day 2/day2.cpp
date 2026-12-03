#include <iostream>
#include <fstream>

bool cmp(char a, char b) {
    std::string reverseOrder = "rvbgyo";
    return reverseOrder.find(a) < reverseOrder.find(b);
}

int getDistance(const std::string& input, const std::string& order) {
    int previousWaypoint = 0;
    int totalDistance = 0;

    for (int i = 0; i < input.length(); i++) {
        for (int j = 0; j < order.length(); j++) {
            if (input[i] == order[j]) {
                totalDistance += (j - previousWaypoint + order.length() - 1) % order.length() + 1;
                previousWaypoint = j;
                break;
            }
        }
    }

    return totalDistance;
}

int main() {

    std::ifstream inputFile("input.txt");

    std::string order = "roygbv";
    std::string input;

    inputFile >> input;

    std::cout << "Part 1: " << getDistance(input, order) << std::endl;

    std::sort(input.begin(), input.end(), cmp);

    std::cout << "Part 2: " << getDistance(input, order) << std::endl;

    return 0;
}