#include "Year2026.h"


#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <map>

int Year2026::DayOne::FirstStar()
{
    std::vector<int> input = {};
    std::fstream MyFile("InputDayOne2026.txt");
    std::string currentLine; 
    while (std::getline(MyFile, currentLine))
    {
        input.push_back(std::stoi(currentLine));
    }
    MyFile.close();
    std::map<int, int> IDCount = {};
    IDCount.insert({ -1,0 });

    for (int i = 0; i < input.size(); i++)
    {
        auto it = IDCount.find(input[i]);
        if (it == IDCount.end())
            IDCount.insert({ input[i],1 });
        else
            it->second++;
    }
    std::map<int, int>::iterator it0 = IDCount.begin();
    std::map<int, int>::iterator it1 = IDCount.begin();
    std::map<int, int>::iterator it2 = IDCount.begin();
    for (auto it = IDCount.begin(); it != IDCount.end(); it++)
    {
        if ( it->second >= it2->second)
        {
            it0 = it1;
            it1 = it2;
            it2 = it;
        }
        else if ( it->second >= it1->second)
        {
            it0 = it1;
            it1 = it;
        }
        else if ( it->second >= it0->second)
        {
            it0 = it;
        }
    }
    std::cout << it0->first << " " << it1->first << " " << it2->first << std::endl;
    return it0->first * it1->first * it2->first;
}

int Year2026::DayOne::SecondStar()
{
    std::vector<int> input = {};
    std::fstream MyFile("InputDayOne2026.txt");
    std::string currentLine;
    while (std::getline(MyFile, currentLine))
    {
        input.push_back(std::stoi(currentLine));
    }
    MyFile.close();
    std::map<int, int> IDCount = {};
    IDCount.insert({ -1,input.size()});
    for (int i = 0; i < input.size(); i++)
    {
        auto it = IDCount.find(input[i]);
        if (it == IDCount.end())
            IDCount.insert({ input[i],1 });
        else
            it->second++;
    }
    std::map<int, int>::iterator it0 = IDCount.begin();
    std::map<int, int>::iterator it1 = IDCount.begin();
    std::map<int, int>::iterator it2 = IDCount.begin();
    for (auto it = IDCount.begin(); it != IDCount.end(); it++)
    {
        if (it->second <= it2->second)
        {
            it0 = it1;
            it1 = it2;
            it2 = it;
        }
        else if (it->second <= it1->second)
        {
            it0 = it1;
            it1 = it;
        }
        else if (it->second <= it0->second)
        {
            it0 = it;
        }
    }
    std::cout << it0->first << " " << it1->first << " " << it2->first << std::endl;
    return it0->first * it1->first * it2->first;
}
