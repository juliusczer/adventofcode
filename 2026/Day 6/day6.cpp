#include <iostream>
#include <fstream>
#include <sstream>
#include <climits>

class node {
public:
    int value = 0;
    std::vector<node*> neighbors;
};

template<int N>
class graph {
public:
    graph() {
        for (int i = 0; i < N; ++i) {
            nodes[i].value = i + 1;
        }
    }

    void connect(int a, int b) {
        node& nodeA = nodes.at(a - 1);
        node& nodeB = nodes.at(b - 1);
        nodeA.neighbors.push_back(&nodeB);
        nodeB.neighbors.push_back(&nodeA);
    }

    int eccentricity(const node& startNode) const {
        std::vector<int> distanceFromStart(N, -1);
        std::queue<const node*> toVisit;

        distanceFromStart[startNode.value - 1] = 0;
        toVisit.push(&startNode);

        int farthestDistance = 0;
        while (!toVisit.empty()) {
            const node* currentNode = toVisit.front();
            toVisit.pop();

            int currentDistance = distanceFromStart[currentNode->value - 1];
            farthestDistance = currentDistance;

            for (const node* neighbor : currentNode->neighbors) {
                if (distanceFromStart[neighbor->value - 1] == -1) {
                    distanceFromStart[neighbor->value - 1] = currentDistance + 1;
                    toVisit.push(neighbor);
                }
            }
        }
        return farthestDistance;
    }

    std::vector<int> center() const {
        std::vector<int> centerIds;
        int smallestEccentricity = INT_MAX;

        for (const node& light : nodes) {
            if (light.neighbors.empty()) continue; 

            int lightEccentricity = eccentricity(light);
            if (lightEccentricity < smallestEccentricity) {
                smallestEccentricity = lightEccentricity;
                centerIds = {light.value};
            } else if (lightEccentricity == smallestEccentricity) {
                centerIds.push_back(light.value);
            }
        }
        return centerIds;
    }

private:
    std::array<node, N> nodes;
};

int main() {
    graph<9999> graph;
    std::string line;
    std::ifstream inputFile("input.txt");

    while (std::getline(inputFile, line)) {

        std::size_t dash = line.find('-');
        int srcNode = std::stoi(line.substr(0, dash));
        std::stringstream targets(line.substr(dash + 1));
        std::string token;

        while (std::getline(targets, token, ',')) {
            graph.connect(srcNode, std::stoi(token));
        }
    }

    std::cout << "Part 1: ";
    for (int id : graph.center()) {
        std::cout << id << std::endl;
    }
    return 0;
}