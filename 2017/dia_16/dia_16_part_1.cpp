#include <bits/stdc++.h>
using namespace std;

int main(){

    string programs = "abcdefghijklmnop";

    string input;
    while(getline(cin, input, ',')){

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
    cout << programs << "\n";
    return 0;
}