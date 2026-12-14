#include "Year2026.h"


#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <map>
#include "AStarAlgo.h"

int Year2026::DayTen::FirstStar()
{
    std::fstream MyFile("InputDay10_2026.txt");

    std::string currentLine;
    std::vector<std::vector<char>> table;
    std::vector<Vec2> shelters;
    std::vector<Vec2> robots;

    int i = 0;
    while (std::getline(MyFile, currentLine))
    {
        table.push_back(std::vector<char>(currentLine.size()));
        int j = 0;
        for (char c : currentLine)
        {
            table[i][j] = c;
            if (c == '@')
                robots.push_back({ i,j });
            if (c == 'S')
                shelters.push_back({ i,j });
            j++;
        }
        i++;
    }
    MyFile.close();

    AStarAlgo astar;
    astar.CreateGridFrom(table);

    AStarAlgo::AStarResult res = astar.FindCheaperPath(robots[0], shelters[0]);
    for (int i = 0; i < robots.size(); i++)
    {
    }

    
    return 0;
}

int Year2026::DayTen::SecondStar()
{
    std::fstream MyFile("InputDay8_2026.txt");

    std::string currentLine;
    std::string key = "";
    long long start = 0;
    int len = 0;
    int i = 0;
    while (std::getline(MyFile, currentLine))
    {
        if (i == 0)
            key = currentLine.substr(currentLine.find(": ") + 2);
        else if (i == 1)
            start = std::stoi(currentLine.substr(currentLine.find(": ") + 2));
        else
            len = std::stoi(currentLine.substr(currentLine.find(": ") + 2));
        i++;
    }
    MyFile.close();
    start += 100000000000000;
    i = 1;
    long long falseSize = key.size();
    while (falseSize < start + len)
    {
        std::string toAdd = key.substr(0, i);
        for (long long c = toAdd.size() - 1; c >= 0; c--)
            key.push_back(toAdd[c]);
        key.erase(0, i);
        falseSize += toAdd.size();
        i++;
    }
    std::string outPassword = key.substr(start - 1, len);
    return 0;
}
