#include <bits/stdc++.h>
using namespace std;

const int TARGET = 361527;

void SPIRAL_PROPAGATION(int& x, int& y, int target){

    int count = 1;
    int steps = 1;

    while(true){
        for(size_t i = 0; i < steps; i++){
            y++;
            count++;
            if(count ==  target) return;
        }
        for(size_t i = 0; i < steps; i++){
            x--;
            count++;
            if(count ==  target) return;
        }
        steps++;
        for(size_t i = 0; i < steps; i++){
            y--;
            count++;
            if(count ==  target) return;
        }
        for(size_t i = 0; i < steps; i++){
            x++;
            count++;
            if(count ==  target) return;
        }
        steps++;
    }
}

int main (){

    int x = 0;
    int y = 0;

    SPIRAL_PROPAGATION(x, y, TARGET);

    int manhattan_dist = abs(x) + abs(y); 

    cout << manhattan_dist << "\n"; // <-- 326

    return 0;
    
}