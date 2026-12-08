#include "Year2026.h"


#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <map>


int Year2026::DayThree::FirstStar()
{
    std::fstream MyFile("InputDay3_2026.txt");
    
    std::string currentLine;
    std::vector<std::string> currentTab;
    while(std::getline(MyFile, currentLine))
        currentTab.push_back(currentLine);

    MyFile.close();
    int squareCount = 0;

    int distanceBetweenSquare = 0;
    int step = 0;

    for (int row = 0; row < currentTab.size(); row++)
    {
        for (int col = 0; col < currentTab[row].size(); col++)
        {
            if (currentTab[row][col] == '.')
                continue;
            // col == #
            for (int compIndex = 1; col + compIndex < currentTab[row].size(); compIndex++)
            {
                // Check Straight square
                if (currentTab[row][col + compIndex] == '.')
                    continue;
                distanceBetweenSquare = compIndex;
                if ((row + distanceBetweenSquare) >= currentTab.size() || col + distanceBetweenSquare >= currentTab[row].size())
                    continue;
                bool isSquare = currentTab[row + distanceBetweenSquare][col] == '#' && currentTab[row + distanceBetweenSquare][col + distanceBetweenSquare] == '#';
                if (isSquare)
                    squareCount++;
            }
        }
    }

    return squareCount;
}

int Year2026::DayThree::SecondStar()
{
    std::fstream MyFile("InputDay3_2026.txt");

    std::string currentLine;
    std::vector<std::string> currentTab;
    while (std::getline(MyFile, currentLine))
        currentTab.push_back(currentLine);

    MyFile.close();
    int squareCount = 0;

    int distanceBetweenSquare = 0;
    int colToCompare = 0;
    int rowToCompare = 0;
    int step = 0;

    for (int row = 0; row < currentTab.size(); row++)
    {
        for (int col = 0; col < currentTab[row].size(); col++)
        {
            if (currentTab[row][col] == '.')
                continue;
            // col == #
            // Check Straight square
            for (int compIndex = 1; col + compIndex < currentTab[row].size(); compIndex++)
            {
                if (currentTab[row][col + compIndex] == '.')
                    continue;
                distanceBetweenSquare = compIndex;
                if ((row + distanceBetweenSquare) >= currentTab.size() || col + distanceBetweenSquare >= currentTab[row].size())
                    continue;
                bool isSquare = currentTab[row + distanceBetweenSquare][col] == '#' && currentTab[row + distanceBetweenSquare][col + distanceBetweenSquare] == '#';
                if (isSquare)
                    squareCount++;
            }

            for (int rowToComp = row + 1; rowToComp < currentTab.size(); rowToComp++)
            {
                for (int colToComp = 0; colToComp < col; colToComp++)
                {
                    if (currentTab[rowToComp][colToComp] == '.')
                        continue;
                    int rowDist = std::abs(row - rowToComp);
                    int colDist = std::abs(col - colToComp);

                    if (rowDist == 0 || colDist == 0)
                        continue;

                    if ((rowToComp + colDist) >= currentTab.size() || (colToComp + rowDist >= currentTab[row].size())
                        || (row + colDist) >= currentTab.size() || (col + rowDist >= currentTab[row].size()))
                        continue;

                    bool isSquare = currentTab[row + colDist][col + rowDist] == '#' && currentTab[rowToComp + colDist][colToComp + rowDist] == '#';
                    if (isSquare)
                        squareCount++;
                }
            }

        }
    }

    return squareCount;
}
