#ifndef MINIMIZER_H
#define MINIMIZER_H

#include "../include/utils.h"

using namespace std;

// Converts the minterms to 3-bit binary strings
vector<string> get_minterms_in_binary(vector <int>);

// Checks if two binary strings differ by only one bit
// this function is helpful in the implementation of
// the minimization algorithm
bool is_differ_by_one_bit(string , string, string&);

// Minimizes the boolean expression using Quine-McCluskey algorithm
// this function implements the Quine-McCluskey algorithm
string minimize(vector<int>);

// Converts the minimized minterms to a boolean expression
// this function converts the output of minimize() to a boolean expression
string get_final_expression(vector<string>);

#endif

