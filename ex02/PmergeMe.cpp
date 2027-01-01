#include "PmergeMe.hpp"

void checkArgsCreateVect(int ac, char**av, std::vector<int>& nums)
{
	if(ac < 2)
		throw std::runtime_error("Error: Program needs at least 1 integer.");

	for(int i = 1; i < ac; i++)
	{
		for(int j = 0; av[i][j] != '\0'; j++)
			if(!isdigit(av[i][j]))
				throw std::runtime_error("Error: Program only takes positive integers.");

		int arg = std::stoi(av[i]);
		nums.push_back(arg);
		if(arg <= 0)
			throw std::runtime_error("Error: Program only takes positive integers.");
	}
}

void makePairs(int& leftOver, const std::vector<int>& nums, std::vector<Pair>& pairs)
{
	std::vector<int>::const_iterator it = nums.begin();
	std::vector<int>::const_iterator itSecond = nums.begin() + 1;
	for(; it + 1 < nums.end(); it += 2)
	{
		int first = *it;
		int second = *itSecond;

		if(first < second)
			pairs.push_back({first, second});
		else
			pairs.push_back({second, first});
		itSecond+=2;
	}
	if(it < nums.end())
		leftOver = *it;
}
