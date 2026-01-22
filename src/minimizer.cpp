#include "../include/minimizer.h"
#include <string>


//========================================
//
//       QUINE MC-CLUSKEY ALGORITHM
//
//========================================
string minimize(vector<int> minterms){
        vector<string> current_stage = get_minterms_in_binary(minterms);
        vector<string> final_prime_implicants;
        string merged;
        while(!current_stage.empty()){
            set<string> next_stage;
            vector<bool> is_grouped(current_stage.size(), false);
            for(int i = 0; i < current_stage.size(); i++){
                for(int j = i + 1; j < current_stage.size(); j++){
                    if(is_differ_by_one_bit(current_stage[i],  current_stage[j], merged)){
                        next_stage.insert(merged);
                        is_grouped[i] = true;
                        is_grouped[j]  = true;
                    }
                }
            }
            for(int i = 0; i < current_stage.size(); i++){
                if(!is_grouped[i]){
                    final_prime_implicants.push_back(current_stage[i]);
                }
            }
            current_stage.assign(next_stage.begin(), next_stage.end());
        }
        string result = get_final_expression(final_prime_implicants);
        return result;
}

bool is_differ_by_one_bit(string m1, string m2, string& result){
    result = m1; int difference_count = 0;
    for(int i = 0; i < m1.length(); i++){
        if (m1[i] != m2[i]){
            result[i] = '-';
            difference_count++;
        }
    }
    return (difference_count == 1);
}

vector<string> get_minterms_in_binary(vector <int> minterms){
    vector <string> binaryMinterms;
    for (int i: minterms){
        binaryMinterms.push_back(decimal_to_3_bit(i));
    }
    return binaryMinterms;
}

string get_final_expression(vector<string> final_prime_implicants){
    string expression = "";
    for(int i = 0, length = final_prime_implicants.capacity(); i < length; i++){

        if (final_prime_implicants[i] == "---") continue;
        if (final_prime_implicants[i][0] != '-')
            expression += (final_prime_implicants[i][0] == '1') ? "x" : "x'";
        if (final_prime_implicants[i][1] != '-')
            expression += (final_prime_implicants[i][1] == '1') ? "y" : "y'";
        if (final_prime_implicants[i][2] != '-')
            expression += (final_prime_implicants[i][2] == '1') ? "z" : "z'";
        
        if (i != length - 1)
            expression += " + ";
    }
    return expression;
}
