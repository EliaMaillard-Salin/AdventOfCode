#include "Utils.h"

#include <iostream>
#include <bitset>
#include <queue>
#include <limits>
#include <list>
#define inf std::numeric_limits<int>::max()

int Utils::FindSmallest(std::vector<int>const & list)
{
	int min = list[0];

	for (int i = 1; i < list.size(); i++)
	{
		if (min > list[i])
			min = list[i];
	}
	return min;

	std::queue<int> q;
	q.push(5);

}

int Utils::FindSmallestID(std::vector<int> const& list)
{
	int minID = 0;

	for (int i = 1; i < list.size(); i++)
	{
		if (list[minID] > list[i])
		{
			minID = i;
		}
	}
	return minID;
}

int Utils::FindBiggestID(std::vector<int> const& list)
{
	int maxID = 0;

	for (int i = 1; i < list.size(); i++)
	{
		if (list[maxID] < list[i])
		{
			maxID = i;
		}
	}
	return maxID;
}

std::string Utils::MD5Algorithm(std::string input)
{
	std::cout << "Input Algo: " + input << std::endl;
	std::string output;
	int sum = input.size() * 8;
	int n = 1;
	bool found = false;
	int padding = 0;
	while (!found)
	{
		if (((512 * n) - 64) >= sum)
		{
			padding = (512 * n) - 64 - sum;
			found = true;
		}
		n++;
	}
	char* completeBuffer = new char[sum + padding];
	int indexInBuufer = 0;
	for (char& _char : input) {
		std::string data = std::bitset<8>(_char).to_string();
		for (char c : data)
			completeBuffer[indexInBuufer++] = c;
	}


	std::cout << "output Algo: " + output << std::endl;

	return output;
}

