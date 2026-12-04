#include <iostream>
#include <fstream>

/**
 * @brief Counts the number of squares in the input file
 * 
 * @param forest char matrix to represent the forest input file
 * @param includeRotated boolean flag to include rotations in total count
 * @return int 
 */
int countSquares(char forest[200][200], bool includeRotated) {
    int totalSquares = 0;
    int maxDy = 0;
    if (includeRotated) {
        maxDy = 199; // Largest deviation within the matrix size
    }

    int firstX, firstY, secondX, secondY, thirdX, thirdY, fourthX, fourthY;

    // Iterate over every character in the forest
    for (int i = 0; i < 200; i++) {
        for (int j = 0; j < 200; j++) {
            // 
            if (forest[i][j] == '#') {
                firstX = i;
                firstY = j;

                for (int dx = 1; dx < 200; dx++) {
                    for (int dy = 0; dy <= maxDy; dy++) {
                        secondX = firstX + dx;
                        secondY = firstY + dy;

                        thirdX  = firstX - dy;
                        thirdY  = firstY + dx;

                        fourthX = secondX - dy;
                        fourthY = secondY + dx;

                        // Skip corners outside of the matrix
                        if (secondX >= 200 || thirdX < 0 || fourthY >= 200) {
                            continue;
                        }

                        // Check if square conditions are satisfied
                        if (   forest[firstX][firstY]   == '#' 
                            && forest[secondX][secondY] == '#' 
                            && forest[thirdX][thirdY]   == '#' 
                            && forest[fourthX][fourthY] == '#') {

                            totalSquares++;
                        }
                    }
                }
            }
        }
    }

    return totalSquares;
}

int main() {

    char forest[200][200];
    std::string forestLine;

    // Start with an empty forest so unread cells are never mistaken for '#'
    for (int i = 0; i < 200; i++) {
        for (int j = 0; j < 200; j++) {
            forest[i][j] = '.';
        }
    }

    // Open and read the input file
    std::ifstream inputFile("input.txt");

    int yidx = 0;
    while (std::getline(inputFile, forestLine)) {
        for (int i = 0; i < (int)forestLine.length(); i++) {
            forest[i][yidx] = forestLine[i];
        }
        yidx++;
    }

    // Count upright squares only for part 1
    std::cout << "Part 1: " << countSquares(forest, false) << std::endl;

    // Count upright and rotated squares for part 2
    std::cout << "Part 2: " << countSquares(forest, true) << std::endl;

    return 0;
}