#include "Year2026.h"


#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <map>

int Year2026::DayTwo::FirstStar()
{
    std::fstream MyFile("InputDay2_2026.txt");
    std::string currentLine;
    std::getline(MyFile, currentLine);
    MyFile.close();

    int stepTaken = 0;
    int colorIndex = 0;
    std::vector<char> colorScheme = { 'r','o','y','g','b','v' };
    bool cFound = false;
    for (char cTarget : currentLine)
    {
        while(!cFound)
        {
            stepTaken++;
            colorIndex++;
            if (colorIndex >= colorScheme.size())
                colorIndex = 0;
            if (cTarget == colorScheme[colorIndex])
                cFound = true;
        }
        cFound = false;
    }
       
    return stepTaken;
}

int Year2026::DayTwo::SecondStar()
{
    std::fstream MyFile("InputDay2_2026.txt");
    std::string currentLine;
    std::getline(MyFile, currentLine);
    MyFile.close();
    std::vector<char> colorFurthest = { 'r','v','b','g','y','o' };

    std::string sortedLine;
    int toSortIndex = 0;
    int k = 0;
    while (toSortIndex < colorFurthest.size())
    {
        for (std::string::iterator itToSort = currentLine.begin(); itToSort < currentLine.end(); itToSort++)
        {
            if (*itToSort == colorFurthest[toSortIndex])
            {
                sortedLine.push_back(*itToSort);
            }
            k++;
        }
        toSortIndex++;
    }

    std::vector<char> colorScheme = { 'r','o','y','g','b','v' };
    int stepTaken = 0;
    int colorIndex = 0;
    bool cFound = false;
    for (char cTarget : sortedLine)
    {
        while (!cFound)
        {
            stepTaken++;
            colorIndex++;
            if (colorIndex >= colorScheme.size())
                colorIndex = 0;
            if (cTarget == colorScheme[colorIndex])
                cFound = true;
        }
        cFound = false;
    }

        return stepTaken;
}
