#include <bits/stdc++.h>
using namespace std;

const unordered_map<char, int> BASE_TIMES = {
    {'|', 2},
    {'-', 3},
    {'F', 5},
    {'7', 7},
    {'L', 11},
    {'J', 13},
};

void PCB_PRINT_TIME(vector<string>& mother_board){
    int64_t total_time_milisseconds = 0;
    for(size_t i = 0; i < mother_board.size(); i++){
        for(size_t j = 0; j < mother_board[0].size(); j++){
            char cell = mother_board[i][j];
            if(cell != '#' && cell != '.'){
                int factor = 1 + i + (j * 1000);
                total_time_milisseconds += BASE_TIMES.at(cell) * factor;
            }
        }
    }
    cout << total_time_milisseconds << "\n";
}

int main(){

    // comando : dia9resp.exe < PLACA_PART1.txt ou PLACA_PART2.txt

    vector<string> mother_board;
    string input;
    while(getline(cin, input))
        mother_board.push_back(input);

    PCB_PRINT_TIME(mother_board); // ans = 7917584989
    return 0;
}