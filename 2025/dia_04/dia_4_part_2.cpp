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

    int N = board.size();
    int M = board[0].size();

    vector<vector<int>> counter(N, vector<int>(M, 0));

    queue<Coord> q;

    for(size_t row = 0; row < N; row++){
        for(size_t col = 0; col < M; col++){
            if(board[row][col] == '@'){
                int count = 0;

                for(const Coord& adj : ADJS){
                    int nx = row + adj.x;
                    int ny = col + adj.y;
                    if(0 <= nx && nx < N && 0 <= ny && ny < M){
                        if(board[nx][ny] == '@') counter[row][col]++;
                    }
                }

                if(counter[row][col] < 4) q.push({row, col});
            }
        }
    }

    int ans = 0;

    while(!q.empty()){
        Coord curr = q.front();
        q.pop();

        if(board[curr.x][curr.y] == '.') continue;

        board[curr.x][curr.y] = '.';
        ans++;

        for(const Coord& adj : ADJS){
            int nx = curr.x + adj.x;
            int ny = curr.y + adj.y;
            if(0 <= nx && nx < N && 0 <= ny && ny < M){
                if(board[nx][ny] == '@'){
                    counter[nx][ny]--;

                    if(counter[nx][ny] < 4) q.push({nx,ny});
                }
            }
        }
    }

    cout << ans << "\n"; // 9000.
    return 0;
}