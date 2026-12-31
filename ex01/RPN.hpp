#ifndef RPN_HPP
#define RPN_HPP

#include <stack>
#include <cctype>
#include <string>
#include <iostream>

bool validateArg(const std::string& input);
bool createStack(const std::string& input);
bool updateResult(const std::string& input, std::stack<int>& nums, const size_t& i);

#endif
