#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <deque>
#include <cctype>
#include <string>
#include <vector>
#include <climits>
#include <cstdlib>
#include <iostream>
#include <stdexcept>

struct Pair
{
	int first;
	int second;
};

void checkArgsCreateVect(int ac, char**av, std::vector<int>& nums);
void makePairs(int& leftOver, const std::vector<int>& nums, std::vector<Pair>& pairs);

#endif
