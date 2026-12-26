#include <bits/stdc++.h>
using namespace std;

struct Hex {
    int q, r;
};

const unordered_map<string, pair<int, int>> DELTAS = {
    {"nw", {0, -1}}, {"n", {-1, 0}}, {"ne", {-1, 1}},
    {"sw", {1, -1}}, {"s", {1, 0}},  {"se", {0, 1}},
};

int distance (Hex a, Hex b){
    return (abs(a.q - b.q) + abs(a.r - b.r) + abs((a.q + a.r) - (b.q + b.r))) / 2;
}

int main(){

    Hex start = {0, 0};
    Hex target = {0, 0};
    int max_dist = 0;

    string input;
    while(getline(cin, input, ',')){
        target.q += DELTAS.at(input).first;
        target.r += DELTAS.at(input).second;

        max_dist = max(max_dist, distance(start, target));
    }

    cout << max_dist << "\n";
    return 0;
}