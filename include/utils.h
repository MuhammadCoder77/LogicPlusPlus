#ifndef UTILS_H
#define UTILS_H
#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <algorithm>
#include <cstdlib>
#include <stack>
#include <map>
using namespace std;
/* Helper functions to print the contents of different vectors */
void print_vector(vector<int>);
void print_vector(vector<char>);
void print_vector(vector<string>);

/* Converts the stack to a vector by .pop() the stack repetitively
and .push_back() to the vector*/
vector<char> stack_to_vector(stack<char> Stack);

/* Converts a decimal number to a 3-bit binary string */
string decimal_to_3_bit(int n);

/* Checks if a character is either '+', '*', '!' or otherwise */
bool is_operator(char c);

#endif

