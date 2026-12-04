#include <iostream>
#include <fstream>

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

    int totalSquares = 0;

    int firstX, firstY, secondX, secondY, thirdX, thirdY, fourthX, fourthY;
    for (int i = 0; i < 200; i++) {
        for (int j = 0; j < 200; j++) {
            if (forest[i][j] == '#') {
                firstX = i;
                firstY = j;

                for (int k = 1; i + k < 200 && j + k < 200; k++) {

                    secondX = i + k;
                    secondY = j;

                    thirdX  = i;
                    thirdY  = j + k;

                    fourthX = i + k;
                    fourthY = j + k;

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

    std::cout << totalSquares << std::endl;

    return 0;
}