#include <bits/stdc++.h>
using namespace std;

int main(){

    int ans = 0;

    string input;
    while(getline(cin, input)){

        unordered_set<string> hashset;
        int count = 0;
        int add = 0;

        stringstream iss(input);
        string token;
        while(iss >> token){
            int curr_set_size = hashset.size();
            hashset.insert(token);
            if(curr_set_size < hashset.size())
                add++;
            count++;
        }

        if(count == add) ans++;
    }

    cout << ans << "\n";
    return 0;
}