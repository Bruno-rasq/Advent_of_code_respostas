#include <bits/stdc++.h>
using namespace std;

int main(){

    vector<string> forest_board;
    string input;
    while(getline(cin, input))
        forest_board.push_back(input);

    int answer = 0;

    for(size_t i = 0; i < forest_board.size(); i++){
        for(size_t j = 0; j < forest_board[0].size(); j++){

            if(forest_board[i][j] == '#'){
                for(size_t nc = j + 1; nc < forest_board[0].size(); nc++){

                    if(forest_board[i][nc] == '#'){
                        int dist = nc - i;
                        int nr = i + dist;

                        if(nr < forest_board.size()){
                            if(forest_board[nr][j] == '#' && forest_board[nr][nc] == '#')
                            answer++;
                        }
                    }
                }
            }
        }
    }

    cout << answer << "\n";
    return 0;
}