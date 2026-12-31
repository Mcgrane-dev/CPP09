#include "PmergeMe.hpp"

bool checkArgs(int ac, char**av)
{
	if(ac < 2)
		return(std::cerr << "Error: Program needs at least 1 integer.\n", false);

	for(int i = 1; i < ac; i++)
	{
		try
		{
			int arg = std::stoi(av[i]);
			if(arg <= 0)
				return(std::cerr << "Error: Program only takes positive integers.\n", false);
			std::cout << arg << " ";
		}
		catch(const std::exception& e)
		{
			std::cerr << "Error: Integer overflow.\n";
			return false;
		}
	}
	return true;
}
