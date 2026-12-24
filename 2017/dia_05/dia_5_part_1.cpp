#include <bits/stdc++.h>
using namespace std;

int main(){

    vector<int> INSTRUCTIONS;
    int INDEX = 0;

    int instruction;
    while(cin >> instruction)
        INSTRUCTIONS.push_back(instruction);

    int STEPS = 0;

    while(true){

        int JUMP = INSTRUCTIONS[INDEX];
        INSTRUCTIONS[INDEX]++;

        INDEX += JUMP;
        STEPS += 1;

        if(INDEX >= INSTRUCTIONS.size() || INDEX < 0)
            break;
    }

    cout << STEPS << "\n";
    return 0;
}