#include <bits/stdc++.h>
using namespace std;

#define REGISTER       map<char, int64_t>
#define INSTRUCTIONS   vector<string>

/*
    snd X   - toca o som na freq do registrador X.
    set X Y - troca o valor do registrador X para Y (ou valor do registrador Y).
    add X Y - adiciona Y (ou valor do registrador Y) ao registrador X.
    mul X Y - multiplica o registrador X pelo valor de Y (ou valor do registrador Y).
    mod X Y - registrador X recebe o resto da divisão de X pelo valor do registrador Y ou valor Y.
    rcv X   - recupera a ultima frequencia tocada caso o registrador X nao seja zero e encerra o loop.
    jgz X Y - pula Y instrucoes apenas se o valor do registrador X for maior que 0.

*/

INSTRUCTIONS      instructions;
REGISTER          registers = {{'a', 0}, {'b', 0}, {'f', 0}, {'i', 0}, {'p', 0}};


void SET_INSTRUCTIONS_LIST(INSTRUCTIONS& instructions){
    string input;
    while(getline(cin, input))
        instructions.push_back(input);
}

int GET_VALUE(string input){
    if(input.size() == 1 && isalpha(input[0]))
        return registers[input[0]];

    return stoi(input);
}

int main(){

    SET_INSTRUCTIONS_LIST(instructions);
    
    int current_instruction = 0;
    int last_frequenci_sound = 0;

    while(current_instruction >= 0 && current_instruction < instructions.size()){

        stringstream iss(instructions[current_instruction]);

        int     offset = 1;
        string  register_x;
        string  instruction;
        iss >>  instruction;
        iss >>  register_x;

        
        if(instruction == "snd"){
            last_frequenci_sound = GET_VALUE(register_x);
        }

        if(instruction == "set"){
            string input;
            iss >> input;
            registers[register_x[0]] = GET_VALUE(input);
        }

        if(instruction == "add"){
            string input;
            iss >> input;
            registers[register_x[0]] += GET_VALUE(input);
        }

        if(instruction == "mul"){
            string input;
            iss >> input;
            registers[register_x[0]] *= GET_VALUE(input);
        }

        if(instruction == "mod"){
            string input;
            iss >> input;
            registers[register_x[0]] %= GET_VALUE(input);
        }

        if(instruction == "rcv"){
            if(registers[register_x[0]] != 0) break;
        }

        if(instruction == "jgz"){
            string input;
            iss >> input;

            if(GET_VALUE(register_x) > 0)
                offset = GET_VALUE(input);
        }

        current_instruction += offset;
    }

    cout << "LAST FREQUENCY: " << last_frequenci_sound << "hz" << "\n";

    return 0;
}