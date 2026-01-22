//========================================

//          TOKENIZER FUNCTION

//========================================
//#include "../include/utils.h"
#include "../include/tokenizer.h"
#include <string>
#include <vector>
using namespace std;

// x + y(x + z) + yz' ---->  {x, +, y, *, (, x, +, z, ), +, y, *, z, !}
vector<char> tokenizer(string expression){
    vector<char> tokens = {' '};
    char variable; 
    for(int i = 0; i < expression.length(); i++){
        variable = tolower(expression[i]);
        if (isspace(expression[i])){
            continue;
        }
        
        else if(variable == 'x' || variable == 'y' || variable == 'z'){
            // if 2nd last element is also a variable and insert AND between the two vars
            if (tokens.back() == 'x' || tokens.back() == 'y' || tokens.back() == 'z' || tokens.back() == '!' || tokens.back() == ')'){
                tokens.push_back('*');
            }
            tokens.push_back(variable);
        }

        else if(expression[i] == '\''){
            tokens.push_back('!');
        } 

        else if (expression[i] == '(' && (tokens.back() == 'x' || tokens.back() == 'y' || tokens.back() == 'z' || tokens.back() == '!' || tokens.back() == ')')){
            tokens.push_back('*');
            tokens.push_back(expression[i]);
        }
        else{
            tokens.push_back(expression[i]);
        }
    }
    tokens.erase(tokens.begin());
    return tokens;
}






