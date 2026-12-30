#include "RPN.hpp"

bool validateArg(const std::string& input)
{
	// Check for digit at start
	if(!isdigit(input[0]))
	{
		std::cerr << "Error: Invalid input - invalid first char.\n";
		return false;
	}
	// Check for space at end
	if(input[input.length() - 1] != '+' && input[input.length() - 1] != '-'
    && input[input.length() - 1] != '*' && input[input.length() - 1] != '/' )
	{
		std::cerr << "Error: Invalid input - invalid last char.\n";
		return false;
	}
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
	// Check for valid spaces
	for(size_t i = 0; i < input.length(); i++)
	{
		if(i < input.length() - 1)
		{
			if(input[i] != ' ' && input[i + 1] != ' ' && i != input.length() - 1)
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
	// Make sure last char is operator
	if(isdigit(input[input.length() - 1]))
	{
		std::cerr << "Error: Invalid input - last char.\n";
		return false;
	}
	if(!isdigit(input[2]))
	{
		std::cerr << "Error: Invalid input - third char.\n";
		return false;
	}
	return true;
}

bool createStack(std::string& input, std::stack<int>& nums)
{
	int result;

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
			updateResult(input, nums, i, result);
	}
	if(nums.size() != 0)
	{
		std::cerr << "Error: Invalid input.\n";
		return false;
	}
	std::cout << "Result: " << result << "\n";
	return true;
}

void updateResult(std::string& input, std::stack<int>& nums, size_t i, int& result)
{
	int right = nums.top();
	nums.pop();
	int left = nums.top();
	nums.pop();

	if(input[i] == '+')
	{
		result = left + right;
		if(i < input.length() - 1)
			nums.push(result);
	}
	else if(input[i] == '-')
	{
		result = left - right;
		if(i < input.length() - 1)
			nums.push(result);
	}
	else if(input[i] == '*')
	{
		result = left * right;
		if(i < input.length() - 1)
			nums.push(result);
	}
	else if(input[i] == '/')
	{
		result = left / right;
		if(i < input.length() - 1)
			nums.push(result);
	}
}
