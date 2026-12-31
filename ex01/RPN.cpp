#include "RPN.hpp"

bool validateArg(const std::string& input)
{
	// Check for valid chars & operator count
	int opCount = 0;
	int numCount = 0;

	for(size_t i = 0; i < input.length(); i++)
	{
		if(!isdigit(input[i]) && input[i] != '+' && input[i] != '-'
		   && input[i] != ' ' && input[i] != '*' && input[i] != '/' )
		{
			std::cerr << "Error: Invalid input - invalid char found.\n";
			return false;
		}
		if(isdigit(input[i]))
			numCount++;
		else if(!isdigit(input[i]) && input[i] != ' ')
			opCount++;
	}
	if(opCount != numCount - 1)
	{
		std::cerr << "Error: Invalid input.\n";
		return false;
	}
	// Check that first 2 chars are digits
	if(!isdigit(input[0]) || !isdigit(input[2]))
	{
		std::cerr << "Error: Invalid input - invalid first 2 chars.\n";
		return false;
	}
	// Check for operator at end
	if(input[input.length() - 1] == ' ' || isdigit(input[input.length() - 1]))
	{
		std::cerr << "Error: Invalid input - invalid last char.\n";
		return false;
	}
	// Check for valid spaces
	for(size_t i = 0; i < input.length(); i++)
	{
		if(i < input.length() - 1)
		{
			if(input[i] != ' ' && input[i + 1] != ' ')
			{
				std::cerr << "Error: Invalid input - no space separating.\n";
				return false;
			}
			if(input[i] == ' ' && input[i + 1] == ' ')
			{
				std::cerr << "Error: Invalid input - 2 spaces in a row.\n";
				return false;
			}
		}
	}
	return true;
}

bool createStack(const std::string& input)
{
	std::stack<int> nums;

	for(size_t i = 0; i < input.length(); i++)
	{
		if(input[i] == ' ')
			continue;
		if(isdigit(input[i]))
		{
			int digit = input[i] - '0';
			nums.push(digit);
		}
		else
		{
			if(nums.size() < 2)
			{
				std::cerr << "Error: Invalid input.\n";
				return false;
			}
			if(!updateResult(input, nums, i))
			{
				std::cerr << "Error: Invalid input - cannot divide digit by zero.\n";
				return false;
			}
		}
	}
	if(nums.size() != 1)
	{
		std::cerr << "Error: Invalid input.\n";
		return false;
	}
	std::cout << "Result: " << nums.top() << "\n";
	return true;
}

bool updateResult(const std::string& input, std::stack<int>& nums, const size_t& i)
{
	int right = nums.top();
	nums.pop();
	int left = nums.top();
	nums.pop();

	if(input[i] == '+')
	{
		nums.push(left + right);
	}
	else if(input[i] == '-')
	{
		nums.push(left - right);
	}
	else if(input[i] == '*')
	{
		nums.push(left * right);
	}
	else if(input[i] == '/')
	{
		if(right == 0)
			return false;
		nums.push(left / right);
	}
	return true;
}
