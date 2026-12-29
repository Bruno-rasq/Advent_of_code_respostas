#include <bits/stdc++.h>
using namespace std;

#define REGISTER       map<char, long long>
#define INSTRUCTIONS   vector<string>
#define QUEUE          queue<long long>

/*
    snd X   - envia o valor de X para o outro programa.
    set X Y - troca o valor do registrador X para Y (ou valor do registrador Y).
    add X Y - adiciona Y (ou valor do registrador Y) ao registrador X.
    mul X Y - multiplica o registrador X pelo valor de Y (ou valor do registrador Y).
    mod X Y - registrador X recebe o resto da divisão de X pelo valor de Y.
    rcv X   - recebe o primeiro valor da fila no registrador X.
    jgz X Y - pula Y instrucoes apenas se o valor do registrador X for maior que 0.
*/

INSTRUCTIONS      inst;
REGISTER          regi = {{'a', 0}, {'b', 0}, {'f', 0}, {'i', 0}, {'p', 0}};


struct Program {

    int          curr_inst    = 0;
    bool         end          = false;
    REGISTER     registers    = regi;
    INSTRUCTIONS instructions = inst;
    QUEUE        awaitqueue;

    void SEND(Program& other_program, long long value){
        other_program.awaitqueue.push(value);
    }

    string GET_INSTRUCTION(){
        return instructions[curr_inst];
    }
};


void SET_INSTRUCTIONS_LIST(INSTRUCTIONS& instructions){
    string input;
    while(getline(cin, input))
        instructions.push_back(input);
}

long long GET_VALUE(string input, Program& program){
    if(input.size() == 1 && isalpha((unsigned char)input[0]))
        return program.registers[input[0]];

    return stoll(input);
}

bool PROCESS_INSTRUCTION(Program& program, Program& other, long long& ans, int id){

    if (program.end) return false;

    // Verifica se o programa terminou suas instrucoes.
    if(program.curr_inst < 0 || program.curr_inst >= program.instructions.size()){
        program.end = true;
        return false;
    }

    stringstream iss(program.GET_INSTRUCTION());

    int     offset = 1;
    string  register_x;
    string  instruction;
    iss >> instruction;
    iss >> register_x;

    if(instruction == "set"){
        string input;
        iss >> input;
        program.registers[register_x[0]] = GET_VALUE(input, program);
    }

    if(instruction == "add"){
        string input;
        iss >> input;
        program.registers[register_x[0]] += GET_VALUE(input, program);
    }

    if(instruction == "mul"){
        string input;
        iss >> input;
        program.registers[register_x[0]] *= GET_VALUE(input, program);
    }

    if(instruction == "mod"){
        string input;
        iss >> input;
        program.registers[register_x[0]] %= GET_VALUE(input, program);
    }

    if(instruction == "jgz"){
        string input;
        iss >> input;

        if(GET_VALUE(register_x, program) > 0)
            offset = GET_VALUE(input, program);
    }

    if(instruction == "rcv"){

        // Programa fica bloqueado enquanto a fila estiver vazia.
        if(program.awaitqueue.empty()) return false;

        long long value = program.awaitqueue.front();
        program.awaitqueue.pop();

        program.registers[register_x[0]] = value;
    }

    if(instruction == "snd"){
        program.SEND(other, GET_VALUE(register_x, program));

        if(id == 1)
            ans++;
    }

    program.curr_inst += offset;

    if(program.curr_inst < 0 || program.curr_inst >= program.instructions.size())
        program.end = true;

    return true;
}

int main(){

    SET_INSTRUCTIONS_LIST(inst);

    Program program1;
    Program program2;

    program1.registers['p'] = 0;
    program2.registers['p'] = 1;

    long long ans = 0;

    while(true){

        bool executed1 = PROCESS_INSTRUCTION(program1, program2, ans, 0);
        bool executed2 = PROCESS_INSTRUCTION(program2, program1, ans, 1);

        // Nenhum programa conseguiu executar.
        // Ambos terminaram ou estão bloqueados.
        if(!executed1 && !executed2)
            break;
    }

    cout << ans << "\n";

    return 0;
}