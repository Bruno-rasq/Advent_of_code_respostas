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
    
    int ans = 0;

    string colorbar;
    while(getline(cin, colorbar)){
        ans += get_min_length(colorbar);
    }

    cout << ans<< "\n"; //7964
    return 0;
}