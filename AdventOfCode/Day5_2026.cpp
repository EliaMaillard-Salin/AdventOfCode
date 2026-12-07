#include "Year2026.h"


#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <map>


enum buttonType
{
    NUMBER,
    MULTIPLY,
    DIVIDE,
    REPLACE,
    OCT,
    BKSP
};

struct Tile
{
    buttonType Type;
    int A;
    int B;
};

Tile ParseTile(std::string in)
{
    Tile newTile;
    if (in.find('*') != -1)
    {
        newTile.Type = MULTIPLY;
        newTile.A = in[2];
    }
    else if (in.find('/') != -1)
    {
        newTile.Type = DIVIDE;
        newTile.A = in[2];
    }
    else if (in.find('->') != -1)
    {
        newTile.Type = REPLACE;
        newTile.A = in[1];
        newTile.B = in[4];
    }
    else if (in.find("oct") != -1)
    {
        newTile.Type = OCT;
    }
    else if (in.find("bksp") != -1)
    {
        newTile.Type = BKSP;
    }
    else  
    {
        newTile.Type = NUMBER;
        newTile.A = in[1];
    }
    return newTile;
}

int Year2026::DayFive::FirstStar()
{
    std::fstream MyFile("InputDay5_2026.txt");

    std::string currentLine;
    std::vector<Tile> currentTab;
    std::getline(MyFile, currentLine);
    while(!currentLine.empty())
    {
        int entryID = currentLine.find('[');
        int endID = currentLine.find(']');
        std::string out = currentLine.substr(entryID, (endID - entryID) + 1);
        currentTab.push_back(ParseTile(out));
        if (endID + 1 < currentLine.size())
            currentLine = currentLine.erase(entryID, endID + 1);
        else
            currentLine = "";
    }
    int sum = 0;
   
    return sum;
}

int Year2026::DayFive::SecondStar()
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
            for (int rowToComp = row; rowToComp < currentTab.size(); rowToComp++)
            {
                for (int colToComp = 0; colToComp < currentTab[rowToComp].size(); colToComp++)
                {
                    if (rowToComp == row && colToComp == 0)
                    {
                        colToComp = col + 1;
                        if (colToComp >= currentTab[rowToComp].size())
                            continue;
                    }

                    if (currentTab[rowToComp][colToComp] == '.')
                        continue;
                    int rowDist = std::abs(row - rowToComp);
                    int colDist = std::abs(col - colToComp);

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
