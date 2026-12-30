#include "RPN.hpp"

int main(int ac, char **av)
{
	if (ac != 2)
		return(std::cerr << "Error: Program needs 2 arguments to run.\n", 1);

	std::stack<int> nums;
	std::string input = av[1];

	if(input.empty() || input.length() < 3)
		return(std::cerr << "Error: Input invalid\n", 1);

	if(!validateArg(input) || !createStack(input, nums))
		return 1;
	// check that at any point int right = 0 then error 
	return 0;
}
