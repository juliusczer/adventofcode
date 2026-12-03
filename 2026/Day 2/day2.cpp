#include <iostream>
#include <fstream>

/**
 * @brief Comparison function for sorting the input with the preferential order of rvbgyo
 * 
 * @param a first char in sequence
 * @param b next char in sequence
 * @return true 
 * @return false 
 */
bool cmp(char a, char b) {
    std::string reverseOrder = "rvbgyo"; // Reverse of original order except for r since r is the starting point
    return reverseOrder.find(a) < reverseOrder.find(b);
}

/**
 * @brief Return the total forward distance traveled given an input string and the waypoint order.
 * 
 * @param input input string
 * @param order waypoint order string
 * @return int 
 */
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

    std::string order = "roygbv";
    std::string input;

    // Open and read the input file
    std::ifstream inputFile("input.txt");
    inputFile >> input;

    // Compute the distance for part 1
    std::cout << "Part 1: " << getDistance(input, order) << std::endl;

    // Sort input to get maximum distance configuration
    std::sort(input.begin(), input.end(), cmp);

    // Compute the distance for part 2
    std::cout << "Part 2: " << getDistance(input, order) << std::endl;

    return 0;
}