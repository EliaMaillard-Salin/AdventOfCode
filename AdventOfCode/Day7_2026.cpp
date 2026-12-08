#include "Year2026.h"


#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <map>

struct Vector2
{
    int x = 0;
    int y = 0;
};


struct Tile
{
    std::string A = "";
    std::string B = "";
    bool isInBetween = false;
    bool isFrom = false;
    Vector2 finalPos;
    Vector2 fromPos;
};

Vector2 GetCoordinateOfTile(std::map<std::string,Tile>& allTiles,Tile t)
{
    if (t.isFrom)
    {
        Vector2 fromVec = GetCoordinateOfTile(allTiles, allTiles[t.A]);
        fromVec.x += t.fromPos.x; fromVec.y += t.fromPos.y;
        return fromVec;
    }
    else if (t.isInBetween)
    {
        Vector2 AVec = GetCoordinateOfTile(allTiles, allTiles[t.A]);
        Vector2 BVec = GetCoordinateOfTile(allTiles, allTiles[t.B]);
        Vector2 finalVec;
        finalVec.x += (AVec.x + BVec.x) / 2; finalVec.y += (AVec.y + BVec.y) / 2;
        return finalVec;
    }
    else
        return t.finalPos;
}

std::string Year2026::DaySeven::FirstStar()
{
    std::fstream MyFile("InputDay7_2026.txt");

    std::string currentLine;
    std::map< std::string, Tile> allTiles;
    int shovelID;
    int i = 0;
    while (std::getline(MyFile, currentLine))
    {
        Tile newTile;
        int i = currentLine.find(" is");
        std::string name = currentLine.substr(0, currentLine.find(" is"));
        if (name == "SHOVEL")
            shovelID = i;
        currentLine = currentLine.erase(0, currentLine.find(" is ") + 4);
        if (currentLine.find("between") != -1)
        {
            newTile.isInBetween = true;
            std::string betweenStr = currentLine.erase(currentLine.find("between "), 8);
            newTile.A = betweenStr.substr(0, betweenStr.find(" and"));
            newTile.B = betweenStr.substr(betweenStr.find(" and ") + 5);
        }
        else if (currentLine.find("at") != -1)
        {
            std::string coordStr = currentLine.erase(currentLine.find("at "), 3);
            newTile.finalPos.x = std::stoi(coordStr.substr(0, coordStr.find(",")));
            newTile.finalPos.y = std::stoi(coordStr.substr(coordStr.find(",") + 1));
        }
        else
        {
            newTile.isFrom = true;
            newTile.A = currentLine.substr(currentLine.find("from ") + 5);
            std::string fromStr = currentLine.substr(0, currentLine.find(" from"));
            newTile.fromPos.x = std::stoi(fromStr.substr(0, fromStr.find(",")));
            newTile.fromPos.y = std::stoi(fromStr.substr(fromStr.find(",") + 1));
        }

        allTiles.insert({ name,newTile });
        i++;
    }
    MyFile.close();

    Vector2 outV = GetCoordinateOfTile(allTiles, allTiles["X"]);
    std::string out = std::to_string(outV.x) + "," + std::to_string(outV.y);

    return out;
}

int Year2026::DaySeven::SecondStar()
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
