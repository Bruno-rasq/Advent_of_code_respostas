#include <bits/stdc++.h>
using namespace std;

int                    coordX = 0;
int                    coordY = 0;
int                    steps  = 0;
string                 path   = "";
pair<int, int>         delta  = {1, 0};
vector<string>         grid;
vector<pair<int, int>> DELTAS = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};

int main(){

    string input;
    while(getline(cin, input))
        grid.push_back(input);

    coordX = 0;
    coordY = grid[0].find('|');

    while(true){
        if(coordX < 0 || coordX >= grid.size() || coordY < 0 || coordY >= grid[0].size())
            break;

        char cell = grid[coordX][coordY];

        if(cell == ' ') break;

        if(isalpha(cell)) path += cell;

        if(cell == '+'){
            for(auto& [dx, dy] : DELTAS){
                if(dx == delta.first && dy == delta.second) continue;
                if(dx == -delta.first && dy == -delta.second) continue;

                int nx = coordX + dx;
                int ny = coordY + dy;

                if(nx >= 0 && nx < grid.size() && ny >= 0 && ny < grid[0].size())
                    if(grid[nx][ny] != ' '){
                        delta = {dx, dy};
                        break;
                    }
            }
        }

        coordX += delta.first;
        coordY += delta.second;
        steps++;
    }

    cout << steps << "\n";
    return 0;
}