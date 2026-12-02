#include "Year2015.h"

#include <vector>
#include <fstream>
#include <string>


int Year2015::DayOne::FirstStar()
{
    int output = 0;
    std::fstream MyFile("InputD1_2015.txt");
    std::string currentLine;
    std::getline(MyFile, currentLine);
    MyFile.close();
    for (char c : currentLine)
    {
        if (c == '(')
            output++;
        if (c == ')')
            output--;
    }
    return output;
}

int Year2015::DayOne::SecondStar()
{
    int output = 0;
    int state = 0;
    int i = 0;
    std::fstream MyFile("InputD1_2015.txt");
    std::string currentLine;
    std::getline(MyFile, currentLine);
    MyFile.close();
    for (char c : currentLine)
    {
        i++;
        if (c == '(')
            state++;
        if (c == ')')
            state--;
        if (state == -1 && output == 0)
            output = i;
    }
    return output;
}