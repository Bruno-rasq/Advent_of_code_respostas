#include <bits/stdc++.h>
using namespace std;

struct Coord { int x,y; };

const vector<Coord> ADJS = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, 
    {0, 1}, {1, -1}, {1, 0}, {1,1}};

int main(){

    string line;
    vector<string> board;
    while(getline(cin, line))
        board.push_back(line);

    int ans = 0;
    int N = board.size();
    int M = board[0].size();

    for(size_t row = 0; row < N; row++){
        for(size_t col = 0; col < M; col++){
            if(board[row][col] == '@'){
                int count = 0;

                for(const Coord& adj : ADJS){
                    int nx = row + adj.x;
                    int ny = col + adj.y;
                    if(0 <= nx && nx < N && 0 <= ny && ny < M){
                        if(board[nx][ny] == '@') count++;
                    }
                }

                if(count < 4) ans++;
            }
        }
    }
    cout << ans << "\n"; // 1389.
    return 0;
}