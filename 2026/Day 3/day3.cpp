#include <iostream>
#include <fstream>

int countSquares(char forest[200][200], bool includeRotated) {
    int totalSquares = 0;
    int maxDy = 0;
    
    if (includeRotated) {
        maxDy = 199;
    }

    int firstX, firstY, secondX, secondY, thirdX, thirdY, fourthX, fourthY;
    for (int i = 0; i < 200; i++) {
        for (int j = 0; j < 200; j++) {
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

                        if (secondX >= 200 || thirdX < 0 || fourthY >= 200) {
                            continue;
                        }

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

    for (int i = 0; i < 200; i++) {
        for (int j = 0; j < 200; j++) {
            forest[i][j] = '.';
        }
    }

    std::ifstream inputFile("input.txt");

    int yidx = 0;
    while (std::getline(inputFile, forestLine)) {
        for (int i = 0; i < (int)forestLine.length(); i++) {
            forest[i][yidx] = forestLine[i];
        }
        yidx++;
    }

    std::cout << "Part 1: " << countSquares(forest, false) << std::endl;
    std::cout << "Part 2: " << countSquares(forest, true) << std::endl;

    return 0;
}