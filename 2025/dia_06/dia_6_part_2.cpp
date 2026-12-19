#include <bits/stdc++.h>
using namespace std;

using INT = __int128_t;

void PROCESSGROUP(vector<queue<char>>& grid, char op, INT& ans){

    vector<INT> values;
    while(true){
        string column = "";

        for(size_t i = 0; i < grid.size(); i++){
            queue<char>& row = grid[i];

            if(!row.empty()){
                column += row.front();
                row.pop();
            }
        }

        if(column.find_first_not_of(' ') == string::npos) break;
        values.push_back(stoll(column));
    }

    INT result = (op == '*' ? 1 : 0);
    for(INT& n : values){
        if(op == '+') result += n;
        else result *= n;
    }

    ans += result;
}

int main(){

    vector<queue<char>> grid;
    string line;
    while(getline(cin, line)){
        queue<char> row;
        for(char ch : line)
            row.push(ch);
        grid.push_back(row);
    }

    // converte a ultima fila em string -> string stream. tornando mais facil e direto
    // de pegar o operador da linha
    queue<char> operatorsline = grid.back();
    grid.pop_back();
    string operators = "";
    while(!operatorsline.empty()){
        operators += operatorsline.front();
        operatorsline.pop();
    }
    stringstream iss(operators);

    INT ans = 0;
    char OPERATOR;
    while(iss >. OPERATOR)
        PROCESSGROUP(grid, OPERATOR, ans);
    
    cout << (long long) ans << "\n";

    return 0;
}