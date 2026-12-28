#include <bits/stdc++.h>
using namespace std;

void DANCE_STEP(string& programs, string input){
    char op = input[0];
    input.erase(0, 1);

    if(op == 's'){
        int length = stoi(input);
        string sub = programs.substr(programs.size() - length, length);
        programs.erase(programs.size() - length, length);
        programs = sub + programs;
    }

    if(op == 'x'){
        int pos = input.find('/');
        int idx1 = stoi(input.substr(0, pos));
        int idx2 = stoi(input.substr(pos + 1));
        char aux = programs[idx1];
        programs[idx1] = programs[idx2];
        programs[idx2] = aux;
    }

    if(op == 'p'){
        int idx1 = -1;
        int idx2 = -1;
        for(size_t i = 0; i < 16; i++){
            if(programs[i] == input[0]) idx1 = i;
            if(programs[i] == input[2]) idx2 = i;
        }

        char aux = programs[idx1];
        programs[idx1] = programs[idx2];
        programs[idx2] = aux;
    }
}

int main(){

    string programs = "abcdefghijklmnop";

    vector<string> commands;

    string input;
    while(getline(cin, input, ','))
        commands.push_back(input);


    // int count = 0;
    // int steps = 0;
    // do{

    //     DANCE_STEP(programs, commands[steps]);
    //     steps = (steps + 1) % commands.size();
    //     count += 1;

    // } while(programs != "abcdefghijklmnop");


    int count_steps = 630000;
    int cycle = 10000;
    int rounds = count_steps / cycle;

    for(size_t i = 0; i < (1000000000 % rounds);  i++)
        for(string command : commands)
            DANCE_STEP(programs, command);
        
    
    
    cout << programs << "\n";
    return 0;
}