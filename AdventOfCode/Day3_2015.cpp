#include "Year2015.h"

#include <vector>
#include <fstream>
#include <string>

struct Vec2
{
    int x;
    int y;
};

int Year2015::DayThree::FirstStar()
{
    std::fstream MyFile("InputD3_2015.txt");
    std::string currentLine;
    std::getline(MyFile, currentLine);
    MyFile.close();

    std::vector<Vec2> alreadyDelivered;
    Vec2 SantPos = { 0,0 };
    alreadyDelivered.push_back(SantPos);
    for (auto c: currentLine)
    {
        if (c == '^')
            SantPos.x++;
        if (c == 'v')
            SantPos.x--;
        if (c == '>')
            SantPos.y++;
        if (c == '<')
            SantPos.y--;
        bool add = true;
        for (Vec2 v : alreadyDelivered)
        {
            if (v.x == SantPos.x && v.y == SantPos.y)
            {
                add = false;
                break;
            }
        }
        if (add)
            alreadyDelivered.push_back(SantPos);
    }
    return alreadyDelivered.size();
}

int Year2015::DayThree::SecondStar()
{
    std::fstream MyFile("InputD3_2015.txt");
    std::string currentLine;
    std::getline(MyFile, currentLine);
    MyFile.close();
    
    bool isSanta = true;
    std::vector<Vec2> alreadyDelivered;
    Vec2 SantPos = { 0,0 };
    Vec2 RobotSantPos = { 0,0 };
    alreadyDelivered.push_back(SantPos);
    for (auto c : currentLine)
    {
        if (c == '^')
            isSanta ? SantPos.x++ : RobotSantPos.x++;
        if (c == 'v')
            isSanta ? SantPos.x-- : RobotSantPos.x--;
        if (c == '>')
            isSanta ? SantPos.y++ : RobotSantPos.y++;
        if (c == '<')
            isSanta ? SantPos.y-- : RobotSantPos.y--;
        bool add = true;
        for (Vec2 v : alreadyDelivered)
        {

            if (isSanta ? (v.x == SantPos.x && v.y == SantPos.y) : (v.x == RobotSantPos.x && v.y == RobotSantPos.y))
            {
                add = false;
                break;
            }
        }
        if (add)
            isSanta ? alreadyDelivered.push_back(SantPos) : alreadyDelivered.push_back(RobotSantPos);
        isSanta = !isSanta;
    }
    return alreadyDelivered.size();
}