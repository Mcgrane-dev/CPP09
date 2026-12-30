#ifndef RPN_HPP
#define RPN_HPP

#include <stack>
#include <cctype>
#include <string>
#include <iostream>
#include <algorithm>

bool validateArg(const std::string& input);
bool createStack(std::string& input, std::stack<int>& nums);
void updateResult(std::string& input, std::stack<int>& nums, size_t i, int& result);

#endif