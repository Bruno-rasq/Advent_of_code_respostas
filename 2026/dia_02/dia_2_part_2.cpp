#include <iostream>
#include <map>
using namespace std;

const map<char, map<char, int>> DISTANCES = {
    {'r', {{'r', 6}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}}},
    {'o', {{'r', 5}, {'o', 6}, {'y', 1}, {'g', 2}, {'b', 3}, {'v', 4}}},
    {'y', {{'r', 4}, {'o', 5}, {'y', 6}, {'g', 1}, {'b', 2}, {'v', 3}}},
    {'g', {{'r', 3}, {'o', 4}, {'y', 5}, {'g', 6}, {'b', 1}, {'v', 2}}},
    {'b', {{'r', 2}, {'o', 3}, {'y', 4}, {'g', 5}, {'b', 6}, {'v', 1}}},
    {'v', {{'r', 1}, {'o', 2}, {'y', 3}, {'g', 4}, {'b', 5}, {'v', 6}}}
};

int main(){
    
    string input;
    getline(cin, input);
    map<char, int> instructions;
    for(const char& chr : input)
        instructions[chr]++;

    int ans = 0;
    int steps = 0;
    char curr_color = 'r';
    while(steps < input.size()){
        int maxDist = 0;
        char next_color = curr_color;
        for(const auto& data : instructions){
            if(data.second > 0){
                char color = data.first;
                int dist = DISTANCES.at(curr_color).at(color);
                if(dist > maxDist){
                    maxDist = dist;
                    next_color = color;
                }
            }
        }
        ans += maxDist;
        curr_color = next_color;
        instructions[curr_color]--;
        steps++;
    }

    cout << ans << "\n";
    return 0;
}