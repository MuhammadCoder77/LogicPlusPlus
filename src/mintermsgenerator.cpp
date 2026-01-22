#include "../include/mintermsgenerator.h"
#include "../include/utils.h"

//========================================
//
//      SHUNTING YARD ALGORITHM
//
//========================================
vector<char> infix_to_postfix(vector<char> tokens){
    stack<char> operators;
    stack<char> postfix;
    map<char, int> precedence;
    precedence['+'] = 1;
    precedence['*'] = 2;
    precedence['!'] = 3;
    for (char c: tokens){
        if (!is_operator(c)){
            postfix.push(c);
        }
        else{
            if (c == '('){
                operators.push(c);
            }
            else if (c == ')'){
                // if we find a ')' then we keep pushing & popping the operators until we hit the matching '('
                while(!operators.empty() && operators.top() != '('){
                    postfix.push(operators.top());
                    operators.pop();
                }
                // pop out the '('
                operators.pop();
            }
            else{
                // if precedence of operators present in the stack is higher than our current operator
                // then we should pop it from the operators stack and place it into the postfix expression
                while(!operators.empty() && (precedence[operators.top()] > precedence[c])){
                    postfix.push(operators.top());
                    operators.pop();
                }
                // push the current operator into the operators stack
                operators.push(c);
            }
        }
    }
    // push any remaining operators into the postfix expression
    while(!operators.empty()){
        postfix.push(operators.top());
        operators.pop();
    }
        
    return stack_to_vector(postfix);
}


//========================================
//
//          STACK EVALUATOR
//
//========================================
bool evaluate(vector<char> postfix, bool x, bool y, bool z){
    bool result;
    map<char, bool> truthValues;
    truthValues['x'] = x;
    truthValues['y'] = y;
    truthValues['z'] = z;
    stack<bool> operands;
    for(char c: postfix){
        if(!is_operator(c)){
            operands.push(truthValues[c]);
        }
        else if(c == '!'){
            bool negation = !operands.top();
            operands.pop();
            operands.push(negation);
        }
        else{
            bool second = operands.top();
            operands.pop();
            bool first = operands.top();
            operands.pop();
            if (c == '+') operands.push(first || second);
            if (c == '*') operands.push(first && second);
        }
    }
    return operands.top();
}

//----------------------------------------------
//
//             MINTERMS GENERATOR
//
//----------------------------------------------

vector<int> get_minterms(vector<char> postfix){
    vector<int> minterms;
    if (evaluate(postfix, 0, 0, 0)) minterms.push_back(0);
    if (evaluate(postfix, 0, 0, 1)) minterms.push_back(1);
    if (evaluate(postfix, 0, 1, 0)) minterms.push_back(2);
    if (evaluate(postfix, 0, 1, 1)) minterms.push_back(3);
    if (evaluate(postfix, 1, 0, 0)) minterms.push_back(4);
    if (evaluate(postfix, 1, 0, 1)) minterms.push_back(5);
    if (evaluate(postfix, 1, 1, 0)) minterms.push_back(6);
    if (evaluate(postfix, 1, 1, 1)) minterms.push_back(7);
    
    return minterms;
}


int count_gates(string boolean_expression){
    vector<char>rpn = infix_to_postfix(tokenizer(boolean_expression));
    int gate_count = 0;
    for(char c: rpn){
        if (is_operator(c) && c != '(' && c != ')') gate_count++;
    }
    return gate_count;
}

string get_random_expression(){
    static int n; 
    srand(time(0));
    std::vector<std::string> unsimplified_expressions = {
    "(x'yz + x'yz') + (xy'z + x'y'z) + (xyz' + xy'z')",
    "x'y + (xyz' + x'yz')",
    "xy + (yz' + y'z')",
    "(xy + xy') + (y + z')",
    "(x'y'z + x'y'z') + (xyz + x'yz)"
};
    return unsimplified_expressions[++n % 5];
}


/*

"(xy + xy') + y'z",


    "(x'yz + xy'z) + x'y'z",

    "(xx + xz) + (yx + yz)",


    "(xyz + xy'z) + x'y'",

    "x'y'z + (xyz + xyz')",

    "(xz + y'z)",




    "(xyz + xyz') + (xy'z' + x'y'z')",

    "(xy'z + xy'z') + (x'yz + x'y'z)",

    "(x'yz' + x'y'z') + yz'",

    "(xyz + xyz') + (xy'z + xy'z') + y'z'",

    "xyz + (x'yz + x'yz')",

    "xyz + (xyz' + xy'z) + (x'yz' + xy'z')",

    "(xyz + xy'z) + (xy'z' + x'y'z')",

    "(x'yz + x'yz') + (x'y'z + x'y'z') + (xyz' + x'yz')",

    "(xyz + xy'z) + (x'y'z + x'y'z')"*/


