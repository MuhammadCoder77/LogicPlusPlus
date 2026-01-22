#include "../include/utils.h"
#include <iostream>

using namespace std;

void print_vector(vector<char> Vector){
    for(char c: Vector){
        cout << c << "   ";
    }
    cout << endl;
}

void print_vector(vector<int> Vector){
    for(int i: Vector){
        cout << i << "   ";
    }
    cout << endl;
}

void print_vector(vector<string> Vector){
    for(string i: Vector){
        cout << i << "   ";
    }
    cout << endl;
}

vector<char> stack_to_vector(stack<char> Stack){
    vector<char> Vector;
    while(!Stack.empty()){
        Vector.push_back(Stack.top());
        Stack.pop();
    }
    reverse(Vector.begin(), Vector.end());
    return Vector;
}

string decimal_to_3_bit(int n) {
    string s = "";
    int b2 = n / 4;        // 4s place
    n %= 4;
    int b1 = n / 2;        // 2s place
    n %= 2;
    int b0 = n;            // 1s place
    s += char('0' + b2);
    s += char('0' + b1);
    s += char('0' + b0);
    return s;
}

bool is_operator(char c){
    return (c == '+' || c == '*' || c == '!' || c == '(' || c == ')' || c == '\'');
}