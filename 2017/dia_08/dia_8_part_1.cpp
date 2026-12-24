#include <bits/stdc++.h>
using namespace std;

using REGISTERS = unordered_map<string, int>;

bool PROCESS_COND(REGISTERS& REG, string& reg, string cond, int value){
    if (cond == "<")  return REG[reg] < value;
    if (cond == "<=") return REG[reg] <= value;
    if (cond == ">")  return REG[reg] > value;
    if (cond == ">=") return REG[reg] >= value;
    if (cond == "==") return REG[reg] == value;
    if (cond == "!=") return REG[reg] != value;

    return false;
}

int main(){

    REGISTERS REG;

    string input;
    while(getline(cin, input)){
        
        string _register, _operation, reg;
        int operation_value, condition_value;
        string trash, condition;
        
        stringstream iss(input);

        // operacao: registrador (inc ou dec) value
        iss >> _register >> _operation >> operation_value;

        // condição: if registradorA (<, <=, >, >=, ==, !=) valor
        iss >> trash >> reg >> condition >> condition_value;

        if(REG.find(_register) == REG.end()) REG[_register] = 0;

        int value = (
            PROCESS_COND(REG, reg, condition, condition_value) ? 
            operation_value : 0);

        if (_operation == "inc") REG[_register] += value;
        else REG[_register] -= value;

    }

    int max_register_value = INT_MIN;
    for(auto& [reg, value] : REG)
        max_register_value = max(max_register_value, value);

    cout << max_register_value << "\n";
    return 0;
}