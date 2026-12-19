#include <bits/stdc++.h>
using namespace std;

const vector<pair<int, int>> DELTAS = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};

const unordered_map<string, char> COMPONENTS = {
    {"0110", 'F'},  
    {"1100", 'L'}, 
    {"1001", 'J'}, 
    {"0011", '7'},
    {"1010", '|'}, 
    {"0101", '-'}
};

const unordered_map<char, array<bool, 4>> COMPONENTS_CONNECTIONS = {
    {'F', {false,   true,   true,   false}},
    {'L', {true,    true,   false,  false}},
    {'7', {false,   false,  true,   true}},
    {'J', {true,    false,  false,  true}},
    {'-', {false,   true,   false,  true}},
    {'|', {true,    false,  true,   false}},
    {'.', {true,    true,   true,   true}},
    {'#', {false,   false,  false,  false}},
};


optional<char> GET_COMPONENT(vector<string>& mother_board, int x, int y){

    array<int, 4> required;
    required.fill(-1);
    
    for(size_t i = 0; i < 4; i++){
        int nx = x + DELTAS[i].first;
        int ny = y + DELTAS[i].second;

        if(0 > nx || nx >= mother_board.size() || 0 > ny || ny >= mother_board[0].size()){
            required[i] = 0;
            continue;
        }

        char cell = mother_board[nx][ny];

        if(cell == '.') continue;

        required[i] = COMPONENTS_CONNECTIONS.at(cell)[(i + 2) % 4];
    }

    vector<char> possibilities;
    for(auto& [id, component] : COMPONENTS){
        bool valid = true;
        for(size_t i = 0; i < 4; i++){
            if(required[i] != -1){
                if((id[i] == '1') != required[i]){
                    valid = false;
                    break;
                }
            }
        }
        if(valid) possibilities.push_back(component);
    }

    if(possibilities.size() == 1) return possibilities[0];

    return nullopt;
}

void PROCESS_MOTHER_BOARD(vector<string>& mother_board){

    while(true){
        bool changed = false; 

        for(size_t i = 0; i < mother_board.size(); i++){
            for(size_t j = 0; j < mother_board[0].size(); j++){

                if(mother_board[i][j] != '.') continue;
                
                optional<char> component = GET_COMPONENT(mother_board, i, j);

                if (component.has_value()){
                    mother_board[i][j] = component.value();
                    changed = true;
                }
            }
        }

        if(!changed) break;
    }  
}

int main(){

    // commando: dia9part1.exe < input.txt > PLACA_PART1.txt
    
    vector<string> mother_board;
    string input;
    while(getline(cin, input))
        mother_board.push_back(input);

    PROCESS_MOTHER_BOARD(mother_board);

    for(const string& line : mother_board)
        cout << line << "\n";

    return 0;
}