#include "Year2026.h"


#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <map>

std::string Year2026::DayEight::FirstStar()
{
    std::fstream MyFile("InputDay8_2026.txt");

    std::string currentLine;
    std::string key = "";
    int start = 0;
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

    i = 1;
    while (key.size() < start + len)
    {
        std::string toAdd = key.substr(i - 1, i);
        for (int c = toAdd.size() -1; c >=0; c--)
            key.push_back(toAdd[c]);
        i++;
    }
    std::string outPassword = key.substr(start-1, len);
    return outPassword;
}

std::string Year2026::DayEight::SecondStar()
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
    return outPassword;
}
