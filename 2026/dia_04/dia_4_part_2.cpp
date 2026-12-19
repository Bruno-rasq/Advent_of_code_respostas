#include <bits/stdc++.h>
using namespace std;

int get_min_length(string& colorbar){

    for(size_t length = 1; length <= colorbar.size(); length++){
        bool valid = true;
        map<int, char> pattern;

        for(size_t i = 0; i < colorbar.size(); i++){
            int pos = i % length;
            char ch = colorbar[i];

            if(ch == '?') continue;

            if(pattern.find(pos) != pattern.end() && pattern.at(pos) != ch){
                valid = false;
                break;
            }

            pattern[pos] = ch;
        }

        if(valid) return length;
    }

    return 0;
}

int main() {
    string giant_colorbar = "";

    string colorbar;
    while(getline(cin, colorbar)){
        giant_colorbar += colorbar;
    }

    cout << get_min_length(giant_colorbar) << "\n"; //1579
    return 0;
}