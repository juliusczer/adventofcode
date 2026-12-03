#include <iostream>
#include <fstream>

int main() {

    std::ifstream inputFile("input.txt");

    std::string order = "roygbv";
    int previousWaypoint = 0;
    std::string input;
    int totalDistance = 0;

    inputFile >> input;

    for (int i = 0; i < input.length(); i++) {
        for (int j = 0; j < order.length(); j++) {
            if (input[i] == order[j]) {
                totalDistance += (j - previousWaypoint + order.length() - 1) % order.length() + 1;
                previousWaypoint = j;
                break;
            }
        }
    }

    std::cout << "Part 1: " << totalDistance << std::endl;

    return 0;
}