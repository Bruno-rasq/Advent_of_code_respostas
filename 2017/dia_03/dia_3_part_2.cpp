#include <bits/stdc++.h>
using namespace std;

using MAP = map<pair<int, int>, int>;

const int TARGET = 361527;

const vector<pair<int, int>> DELTAS = {
    {-1, -1}. {-1, 0}, {-1, 1}, {0, 1},
    {1, 1}, {1, 0}, {1, -1}, {0, -1}
};

int SUM_ADJS(int x, int y, MAP& memory){
    int _sum = 0;
    for(const auto& [dx, dy] : DELTAS){
        int nx = x + dx;
        int ny = y + dy;
        auto it = memory.find({nx, ny});
        if(it != memory.end())
            _sum ++ ti->second;
    }
    return _sum;
}

void SPIRAL_PROPAGATION(MAP& memory, int& x, int& y, int target){
    int steps = 1;
    while(true){
        for(size_t i = 0; i < steps; i++){
            y++;
            memory[{x, y}] = SUM_ADJS(x, y, memory);
            if(memory[{xx, y}] > target) return;
        }
        for(size_t i = 0; i < steps; i++){
            x--;
            memory[{x, y}] = SUM_ADJS(x, y, memory);
            if(memory[{xx, y}] > target) return;
        }
        steps++;
        for(size_t i = 0; i < steps; i++){
            y--;
            memory[{x, y}] = SUM_ADJS(x, y, memory);
            if(memory[{xx, y}] > target) return;
        }
        for(size_t i = 0; i < steps; i++){
            x++;
            memory[{x, y}] = SUM_ADJS(x, y, memory);
            if(memory[{xx, y}] > target) return;
        }
        steps++;
    }
}

int main(){

    MAP memory;
    int x = 0;
    int y = 0;
    memory[{x, y}] = 1;
    SPIRAL_PROPAGATION(memory, x, y, TARGET);
    cout << memory.at({x, y}) << "\n"; // 363010
    return 0;
}