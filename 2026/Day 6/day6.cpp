#include <iostream>
#include <fstream>
#include <sstream>
#include <climits>

// Defines coordinate points and equivalency check
struct point {
    int x = 0;
    int y = 0;
    bool operator==(const point& other) const { 
        return x == other.x && y == other.y; 
    }
};

// Defines node structures, every node has a numerical value and a list of neighboring nodes
class node {
public:
    int value = 0;
    std::vector<node*> neighbors;
};

/**
 * @brief Defines the graph structure
 * 
 * @tparam N - Largest node value in the graph
 */
template<int N>
class graph {
public:
    /**
     * @brief Constructs an graph of nodes 1 to N of size N
     * 
     */
    graph() {
        for (int i = 0; i < N; ++i) {
            nodes[i].value = i + 1;
        }
    }

    /**
     * @brief Connects two node values together in the graph
     * 
     * @param a node value 1
     * @param b node value 2
     */
    void connect(int a, int b) {
        node& nodeA = nodes.at(a - 1);
        node& nodeB = nodes.at(b - 1);
        nodeA.neighbors.push_back(&nodeB);
        nodeB.neighbors.push_back(&nodeA);
    }

    /**
     * @brief Calculates the number of connections it takes to get from one node to every other node
     * 
     * @param startNode node to start from
     * @return std::vector<int> 
     */
    std::vector<int> distancesFrom(const node& startNode) const {
        std::vector<int> distanceFromStart(N, -1);
        std::queue<const node*> toVisit;

        distanceFromStart[startNode.value - 1] = 0;
        toVisit.push(&startNode);

        while (!toVisit.empty()) {
            const node* currentNode = toVisit.front();
            toVisit.pop();

            int currentDistance = distanceFromStart[currentNode->value - 1];
            for (const node* neighbor : currentNode->neighbors) {
                if (distanceFromStart[neighbor->value - 1] == -1) {
                    distanceFromStart[neighbor->value - 1] = currentDistance + 1;
                    toVisit.push(neighbor);
                }
            }
        }
        return distanceFromStart;
    }

    /**
     * @brief Calculates the distance from a node to the farthest node from it.
     * 
     * @param startNode node to start from
     * @return int 
     */
    int eccentricity(const node& startNode) const {
        std::vector<int> distances = distancesFrom(startNode);
        return *std::max_element(distances.begin(), distances.end());
    }

    /**
     * @brief Determines the node value in the center of the graph
     * 
     * @return std::vector<int> 
     */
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

    /**
     * @brief Determines the cooridinates of every node in the graph
     * 
     * @return std::vector<point> 
     */
    std::vector<point> gridPositions() const {
        std::vector<const node*> corners;
        for (const node& light : nodes) {
            if (light.neighbors.size() == 2) corners.push_back(&light);
        }

        const node& cornerA = *corners[0];
        std::vector<int> distanceFromA = distancesFrom(cornerA);

        const node* cornerB = corners[1];
        for (const node* corner : corners) {
            if (corner != &cornerA && distanceFromA[corner->value - 1] < distanceFromA[cornerB->value - 1]) {
                cornerB = corner;
            }
        }
        std::vector<int> distanceFromB = distancesFrom(*cornerB);
        int sideLength = distanceFromA[cornerB->value - 1] + 1;

        std::vector<point> positions(N);
        for (const node& light : nodes) {
            int dA = distanceFromA[light.value - 1];
            int dB = distanceFromB[light.value - 1];
            int y = (dA + dB - (sideLength - 1)) / 2;
            int x = dA - y;
            positions[light.value - 1] = {x, y};
        }
        return positions;
    }

    /**
     * @brief Orients the graph to line up nodes 1, 2, and 3 with the given coordinates and returns the coordinate of a given node value.
     * 
     * @param target1 (47, 30)
     * @param target2 (29, 59)
     * @param target3 (56, 35)
     * @param lightId 2026
     * @return point 
     */
    point orient(point target1, point target2, point target3, int lightId) const {
        std::vector<point> positions = gridPositions();

        for (int variant = 0; variant < 8; ++variant) {
            auto transform = [variant](point p) {
                if (variant & 4) std::swap(p.x, p.y);
                if (variant & 1) p.x = -p.x;
                if (variant & 2) p.y = -p.y;
                return p;
            };

            point light1 = transform(positions[0]);
            int shiftX = target1.x - light1.x;
            int shiftY = target1.y - light1.y;
            auto place = [&](point p) {
                p = transform(p);
                return point{p.x + shiftX, p.y + shiftY};
            };

            if (place(positions[1]) == target2 && place(positions[2]) == target3) {
                return place(positions[lightId - 1]);
            }
        }
    }

private:
    std::array<node, N> nodes;
};

int main() {
    graph<9999> graph;
    std::string line;

    // Open and read the input file
    std::ifstream inputFile("input.txt");
    while (std::getline(inputFile, line)) {

        // Parse source node from connection nodes
        std::size_t dash = line.find('-');
        int srcNode = std::stoi(line.substr(0, dash));
        std::stringstream targets(line.substr(dash + 1));
        std::string token;

        // Establish connections in graph structure
        while (std::getline(targets, token, ',')) {
            graph.connect(srcNode, std::stoi(token));
        }
    }

    // Part 1 - Print the center node value
    std::cout << "Part 1: ";
    for (int id : graph.center()) {
        std::cout << id << std::endl;
    }

    // Part 2 - Print the 2026 node coordinate with reoriented graph
    point answer = graph.orient({47, 30}, {29, 59}, {56, 35}, 2026);
    std::cout << "Part 2: " << answer.x << "," << answer.y << std::endl;
    return 0;
}