#include "Year2015.h"



#include <vector>
#include <fstream>
#include <string>

int Year2015::DayTwo::FirstStar()
{
    int output = 0;
    std::fstream MyFile("InputD2_2015.txt");
    std::string currentLine;
    while (std::getline(MyFile, currentLine))
    {
        int l = std::stoi(currentLine.substr(0, currentLine.find('x')));
        currentLine = currentLine.erase(0, currentLine.find('x') + 1);
        int w = std::stoi(currentLine.substr(0, currentLine.find('x')));
        currentLine = currentLine.erase(0, currentLine.find('x') + 1);
        int h = std::stoi(currentLine);
        int out = 2 * l * w + 2 * w * h + 2 * h * l;
        out += Utils::FindSmallest({ l * w,w * h,h * l });
        output += out;
    }
    return output;
}

int Year2015::DayTwo::SecondStar()
{
    int output = 0;
    std::fstream MyFile("InputD2_2015.txt");
    std::string currentLine;
    while (std::getline(MyFile, currentLine))
    {
        int l = std::stoi(currentLine.substr(0, currentLine.find('x')));
        currentLine = currentLine.erase(0, currentLine.find('x') + 1);
        int w = std::stoi(currentLine.substr(0, currentLine.find('x')));
        currentLine = currentLine.erase(0, currentLine.find('x') + 1);
        int h = std::stoi(currentLine);
        std::vector<int> withoutBiggest = { l,w,h };
        withoutBiggest.erase(withoutBiggest.begin()+Utils::FindBiggestID(withoutBiggest));
        int out = withoutBiggest[0] + withoutBiggest[0] + withoutBiggest[1] + withoutBiggest[1];
        out += l * w * h;
        output += out;
    }
    return output;
}