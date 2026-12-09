#include "Year2026.h"


#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <map>

bool CanGoUp(std::vector<std::string>& table, int i, int j)
{
    return (table[i - 1][j] == '|' || table[i - 1][j] == 'F' || table[i - 1][j] == '7');
}
bool CanGoDown(std::vector<std::string>& table, int i, int j)
{
    return (table[i + 1][j] == '|' || table[i + 1][j] == 'L' || table[i + 1][j] == 'J');
}
bool CanGoLeft(std::vector<std::string>& table, int i, int j)
{
    return (table[i][j - 1] == '-' || table[i][j - 1] == 'F' || table[i][j - 1] == 'L');
}
bool CanGoRight(std::vector<std::string>& table, int i, int j)
{
    return (table[i][j + 1] == '-' || table[i][j + 1] == 'J' || table[i][j + 1] == '7');
}

bool CannotGoUp(std::vector<std::string>& table, int i, int j)
{
    return (table[i - 1][j] == '#' || table[i - 1][j] == '-' || table[i - 1][j] == 'J' || table[i - 1][j] == 'L');
}
bool CannotGoDown(std::vector<std::string>& table, int i, int j)
{
    return (table[i + 1][j] == '#' || table[i + 1][j] == '-' || table[i + 1][j] == 'F' || table[i + 1][j] == '7');
}
bool CannotGoLeft(std::vector<std::string>& table, int i, int j)
{
    return (table[i][j - 1] == '#' || table[i][j - 1] == '|' || table[i][j - 1] == 'J' || table[i][j - 1] == '7');
}
bool CannotGoRight(std::vector<std::string>& table, int i, int j)
{
    return (table[i][j + 1] == '#' || table[i][j + 1] == '|' || table[i][j + 1] == 'L' || table[i][j + 1] == 'F');
}



long long CalculValue(char symbol, int row, int col)
{
    long long value = 0;
    switch (symbol)
    {
    case '-':
        value = 3;
        break;
    case '|':
        value = 2;
        break;
    case 'F':
        value = 5;
        break;
    case '7':
        value = 7;
        break;
    case 'L':
        value = 11;
        break;
    case 'J':
        value = 13;
        break;
    }

    return value * ( 1 + row + (col * 1000) );
}

long long Year2026::DayNine::FirstStar()
{
    std::fstream MyFile("InputDay9_2026.txt");

    std::string currentLine;
    std::vector<std::string> table;
    while (std::getline(MyFile, currentLine))
    {
        table.push_back(currentLine);
    }
    MyFile.close();

    bool tableCompleted = false;

    while (!tableCompleted)
    {
        tableCompleted = true;
        for (int i = 0; i < table.size(); i++)
        {
            for (int j = 0; j < table[i].size(); j++)
            {
                if (table[i][j] != '.')
                    continue;
                // Corner
                if (i == 0 && j == 0)
                {
                    table[i][j] = 'F';
                    tableCompleted = false;
                    continue;
                }
                if (i == 0 && j == table[i].size() - 1)
                {
                    table[i][j] = '7';
                    tableCompleted = false;
                    continue;
                }
                if (i == table.size() - 1 && j == 0)
                {
                    table[i][j] = 'L';
                    tableCompleted = false;
                    continue;
                }
                if (i == table.size() - 1 && j == table[i].size() - 1)
                {
                    table[i][j] = 'J';
                    tableCompleted = false;
                    continue;
                }
                // Check Sides
                bool onRightSide = j+ 1 == table[i].size();
                bool onLeftSide = j - 1 < 0;
                bool onTopSide = i - 1 < 0;
                bool onBottomSide = i + 1 == table.size();
                
                int canGoUp = 0;
                int canGoDown = 0;
                int canGoLeft = 0;
                int canGoRight = 0;

                if (!onTopSide && CanGoUp(table, i, j))
                    canGoUp = 1;
                if (!onBottomSide && CanGoDown(table, i, j))
                    canGoDown = 1;
                if (!onLeftSide && CanGoLeft(table, i, j))
                    canGoLeft = 1;
                if (!onRightSide && CanGoRight(table, i, j))
                    canGoRight = 1;
                if (onTopSide || CannotGoUp(table, i, j))
                    canGoUp = -1;
                if (onBottomSide || CannotGoDown(table, i, j))
                    canGoDown = -1;
                if (onLeftSide || CannotGoLeft(table, i, j))
                    canGoLeft = -1;
                if (onRightSide || CannotGoRight(table, i, j))
                    canGoRight = -1;
                // Straights
                if ((canGoUp == 1 && canGoDown == 1) || (canGoLeft == -1 && canGoRight == -1) )
                {
                    table[i][j] = '|';
                    tableCompleted = false;
                    continue;
                }
                if ((canGoLeft == 1 && canGoRight == 1) || (canGoUp == -1 && canGoDown == -1))
                {
                    table[i][j] = '-';
                    tableCompleted = false;
                    continue;
                }

                // Corners
                if ((canGoRight == 1 && canGoUp == 1) || (canGoLeft == -1 && canGoDown == -1) )
                {
                    table[i][j] = 'L';
                    tableCompleted = false;
                    continue;
                }
                if ((canGoRight == 1 && canGoDown == 1) || (canGoLeft == -1 && canGoUp == -1))
                {
                    table[i][j] = 'F';
                    tableCompleted = false;
                    continue;
                }
                if ((canGoLeft == 1 && canGoDown == 1) || (canGoRight == -1 && canGoUp == -1))
                {
                    table[i][j] = '7';
                    tableCompleted = false;
                    continue;
                }
                if ((canGoLeft == 1 && canGoUp == 1) || (canGoRight == -1 && canGoDown == -1))
                {
                    table[i][j] = 'J';
                    tableCompleted = false;
                    continue;
                }

            }
        }
    }
    long long sum = 0;
    for (int i = 0; i < table.size(); i++)
    {
        for (int j = 0; j < table[i].size(); j++)
        {
            sum += CalculValue(table[i][j], i, j);
        }
    }
    return sum;
}

long long Year2026::DayNine::SecondStar()
{
    std::fstream MyFile("InputDay9_2026.txt");

    std::string currentLine;
    std::vector<std::string> table;
    while (std::getline(MyFile, currentLine))
    {
        table.push_back(currentLine);
    }
    MyFile.close();

    bool tableCompleted = false;

    while (!tableCompleted)
    {
        tableCompleted = true;
        for (int i = 0; i < table.size(); i++)
        {
            for (int j = 0; j < table[i].size(); j++)
            {
                if (table[i][j] != '.')
                    continue;
                // Corner
                if (i == 0 && j == 0)
                {
                    table[i][j] = 'F';
                    tableCompleted = false;
                    continue;
                }
                if (i == 0 && j == table[i].size() - 1)
                {
                    table[i][j] = '7';
                    tableCompleted = false;
                    continue;
                }
                if (i == table.size() - 1 && j == 0)
                {
                    table[i][j] = 'L';
                    tableCompleted = false;
                    continue;
                }
                if (i == table.size() - 1 && j == table[i].size() - 1)
                {
                    table[i][j] = 'J';
                    tableCompleted = false;
                    continue;
                }
                // Check Sides
                bool onRightSide = j + 1 == table[i].size();
                bool onLeftSide = j - 1 < 0;
                bool onTopSide = i - 1 < 0;
                bool onBottomSide = i + 1 == table.size();

                int canGoUp = 0;
                int canGoDown = 0;
                int canGoLeft = 0;
                int canGoRight = 0;

                if (!onTopSide && CanGoUp(table, i, j))
                    canGoUp = 1;
                if (!onBottomSide && CanGoDown(table, i, j))
                    canGoDown = 1;
                if (!onLeftSide && CanGoLeft(table, i, j))
                    canGoLeft = 1;
                if (!onRightSide && CanGoRight(table, i, j))
                    canGoRight = 1;
                if (onTopSide || CannotGoUp(table, i, j))
                    canGoUp = -1;
                if (onBottomSide || CannotGoDown(table, i, j))
                    canGoDown = -1;
                if (onLeftSide || CannotGoLeft(table, i, j))
                    canGoLeft = -1;
                if (onRightSide || CannotGoRight(table, i, j))
                    canGoRight = -1;
                // Straights
                if ((canGoUp == 1 && canGoDown == 1) || (canGoLeft == -1 && canGoRight == -1))
                {
                    table[i][j] = '|';
                    tableCompleted = false;
                    continue;
                }
                if ((canGoLeft == 1 && canGoRight == 1) || (canGoUp == -1 && canGoDown == -1))
                {
                    table[i][j] = '-';
                    tableCompleted = false;
                    continue;
                }
                // Corners
                if ((canGoRight == 1 && canGoUp == 1) || (canGoLeft == -1 && canGoDown == -1))
                {
                    table[i][j] = 'L';
                    tableCompleted = false;
                    continue;
                }
                if ((canGoRight == 1 && canGoDown == 1) || (canGoLeft == -1 && canGoUp == -1))
                {
                    table[i][j] = 'F';
                    tableCompleted = false;
                    continue;
                }
                if ((canGoLeft == 1 && canGoDown == 1) || (canGoRight == -1 && canGoUp == -1))
                {
                    table[i][j] = '7';
                    tableCompleted = false;
                    continue;
                }
                if ((canGoLeft == 1 && canGoUp == 1) || (canGoRight == -1 && canGoDown == -1))
                {
                    table[i][j] = 'J';
                    tableCompleted = false;
                    continue;
                }

                // Check Other Possibilities
                if (((canGoUp == 1 && canGoRight != -1) || (canGoUp != -1 && canGoRight == 1)) &&
                    ((canGoLeft == -1 && canGoDown != 1) || (canGoLeft != -1 && canGoDown == 1)))
                {
                    table[i][j] = 'L';
                    tableCompleted = false;
                    continue;
                }
                if (((canGoDown == 1 && canGoRight != -1) || (canGoDown != -1 && canGoRight == 1)) &&
                    ((canGoUp == -1 && canGoLeft != 1) || (canGoUp != -1 && canGoLeft == 1)))
                {
                    table[i][j] = 'F';
                    tableCompleted = false;
                    continue;
                }
                if (((canGoLeft == 1 && canGoDown != -1) || (canGoLeft != -1 && canGoDown == 1)) &&
                    ((canGoUp == -1 && canGoRight != 1) || (canGoUp != -1 && canGoRight == 1)))
                {
                    table[i][j] = '7';
                    tableCompleted = false;
                    continue;
                }
                if (((canGoLeft == 1 && canGoUp != -1) || (canGoLeft != -1 && canGoUp == 1)) &&
                    ((canGoRight == -1 && canGoDown != 1) || (canGoRight != -1 && canGoDown == 1)))
                {
                    table[i][j] = 'J';
                    tableCompleted = false;
                    continue;
                }
                if (((canGoUp == 1 && canGoDown != -1) || (canGoUp != -1 && canGoDown == 1)) &&
                    ((canGoLeft == -1 && canGoRight != 1) || (canGoRight == -1 && canGoLeft != 1)))
                {
                    table[i][j] = '|';
                    tableCompleted = false;
                    continue;
                }
                if (((canGoLeft == 1 && canGoRight != -1) || (canGoLeft != -1 && canGoRight == 1)) &&
                    ((canGoUp == -1 && canGoDown != 1) || (canGoUp != -1 && canGoDown == 1)))
                {
                    table[i][j] = '-';
                    tableCompleted = false;
                    continue;
                }
            }
        }
    }
    for (int i = 0; i < table.size(); i++)
    {
        std::cout << table[i] << std::endl;
    }

    long long sum = 0;
    for (int i = 0; i < table.size(); i++)
    {
        for (int j = 0; j < table[i].size(); j++)
        {
            sum += CalculValue(table[i][j], i, j);
        }
    }
    return sum;
}
