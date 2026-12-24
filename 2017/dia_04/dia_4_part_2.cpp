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

            map<char, int> frequencies;

            for(char& ch : token){
                if(frequencies.find(ch) == frequencies.end())
                    frequencies[ch] = 0;
                frequencies[ch]++;
            }

            string data = "";

            for(auto& [ch, freq] : frequencies)
                data += to_string(ch) + to_string(freq);

            int curr_set_size = hashset.size();
            hashset.insert(data);
            if(curr_set_size < hashset.size())
                add++;
            count++;
        }

        if(count == add) ans++;
    }

    cout << ans << "\n";
    return 0;
}