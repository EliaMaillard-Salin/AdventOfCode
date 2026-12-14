#pragma once

#include <vector>
#include <string>



namespace Utils
{
	int FindSmallest(std::vector<int>const& list);
	int FindSmallestID(std::vector<int>const& list);
	int FindBiggestID(std::vector<int>const& list);

	std::string MD5Algorithm(std::string input);
};