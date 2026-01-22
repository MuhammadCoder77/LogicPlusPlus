#ifndef MINTERMSGENERATOR_H
#define MINTERMSGENERATOR_H
#include "../include/utils.h"
#include "../include/tokenizer.h"
using namespace std;

/* Evaluates the boolean expression, input to it in postfix notation, and returns either 0 or 1
based on the truth values of the variables. */
bool evaluate(vector<char>, bool, bool, bool);

/* Generates the minterms of the boolean expression, uses the above declared evaluate function to
get minterms. This function evaluates the boolean expression for all possible combinations of
truth values and checks if the function evaluates to 1 or not. */
vector<int> get_minterms(vector<char>);

/* Converts the input tokenized boolean expression from infix notation to postfix reverse
polish notation. This notation is makes it easy to evaluate the boolean expression using a stack
evaluator. */
vector<char> infix_to_postfix(vector<char>);

/* Counts the number of boolean operators in the postfix expression
which is the same as number of gates required to construct the
circuit of the original expression*/
int count_gates(string);

/* Returns a random boolean expression */
string get_random_expression();
#endif




