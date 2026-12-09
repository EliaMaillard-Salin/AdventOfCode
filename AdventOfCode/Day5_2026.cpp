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

int GetOCTValue(int in)
{
    if (in == 0)
        return 0;
    std::string out;
    int i = 0;
    while (std::pow(8, i) < in)
        i++;
    if (std::pow(8, i) > in)
        i--;
    for (;i > -1; i--)
    {
        int currentOctPow = std::pow(8, i);
        int j = 1;
        while (in > currentOctPow * j)
            j++;
        if (currentOctPow* j > in)
            j--;
        in -= currentOctPow * j;
        out.append(std::to_string(j));
    }
    return std::stoi(out);
}

Tile ParseTile(std::string in)
{
    Tile newTile;
    if (in.find('*') != -1)
    {
        newTile.Type = MULTIPLY;
        newTile.A = std::stoi(in.substr(2, in.find(']') - 2));
    }
    else if (in.find('/') != -1)
    {
        newTile.Type = DIVIDE;
        newTile.A = std::stoi(in.substr(2, in.find(']') - 2));
    }
    else if (in.find('->') != -1)
    {
        newTile.Type = REPLACE;
        newTile.A = std::stoi(in.substr(1, in.find('-') - 1));
        int k = in.find('>');
        newTile.B = std::stoi(in.substr(k + 1, in.find(']') - k));;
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
        newTile.A = std::stoi(in.substr(1, in.find(']') - 1));
    }
    return newTile;
}
int ApplyTile(Tile t, int valueIn)
{
    std::string val = std::to_string(valueIn);
    switch (t.Type)
    {
    case NUMBER:
        return std::stoi(std::to_string(valueIn).append(std::to_string(t.A)));
    case MULTIPLY:
        return valueIn * t.A;
    case DIVIDE:
        return valueIn / t.A;
    case REPLACE:
        for (int i = 0; i < val.size();i++)
        {
            if (val[i] - '0' == t.A)
            {
                val[i] = t.B + '0';
            }
        }
        return std::stoi(val);
    case OCT:
        return GetOCTValue(valueIn);
    case BKSP: 
        if (val.size() == 1)
            return 0;
        val.pop_back();
        return std::stoi(val);
    default:
        break;
    }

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
    std::vector<int> timeFound = {};
    for (int o = 0; o < currentTab.size(); o++)
    {
        int cSum1 = 0;
        cSum1 = ApplyTile(currentTab[o],cSum1);
        if (std::find(timeFound.begin(), timeFound.end(), cSum1) == timeFound.end())
            timeFound.push_back(cSum1);

        for (int i = 0; i< currentTab.size();i++)
        {
            int csum2 = 0;
            csum2 = ApplyTile(currentTab[o],csum2);
            csum2 = ApplyTile(currentTab[i], csum2);
            if (std::find(timeFound.begin(), timeFound.end(), csum2) == timeFound.end())
                timeFound.push_back(csum2);

            for (int j = 0; j < currentTab.size();j++)
            {
                int cSum3 = 0;
                cSum3 = ApplyTile(currentTab[o], cSum3);
                cSum3 = ApplyTile(currentTab[i], cSum3);
                cSum3 = ApplyTile(currentTab[j], cSum3);
                if (std::find(timeFound.begin(), timeFound.end(), cSum3) == timeFound.end())
                    timeFound.push_back(cSum3);
            }
        }
    }

    for (int i : timeFound)
        sum += i;

    return sum;
}



int Year2026::DayFive::SecondStar()
{
    std::fstream MyFile("InputDay5_2026.txt");

    std::string currentLine;
    std::vector<Tile> currentTab;
    std::getline(MyFile, currentLine);
    while (!currentLine.empty())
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
    std::vector<int> timeFound = {};
    int lockedButton = 0;
    int tempS = 0;

    for (int i = 0; i < currentTab.size();i++)
    {
        int cSum = 0;
        cSum = ApplyTile(currentTab[i], cSum);

    }


    for (int i : timeFound)
        sum += i;

    return sum;
}
