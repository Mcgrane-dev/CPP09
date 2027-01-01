#include "PmergeMe.hpp"

int main(int ac, char** av)
{
	int leftOver = 0;
	std::vector<int> nums;
	std::vector<Pair> pairs;

	try{checkArgsCreateVect(ac, av, nums);}
	catch(const std::exception& e){return(std::cerr<<e.what()<<'\n',1);}

	std::vector<int>::const_iterator it = nums.begin();
	for(; it != nums.end(); it++)
		std::cout << *it << " ";
	std::cout << "\n";

	makePairs(leftOver, nums, pairs);

	std::vector<Pair>::const_iterator itP;
	for(itP = pairs.begin(); itP != pairs.end(); itP ++)
		std::cout << "(" << itP->first << ", " << itP->second << ") ";
	if(leftOver != 0)
		std::cout << leftOver;
	std::cout << "\n";
	
	return 0;
}
