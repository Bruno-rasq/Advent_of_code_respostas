#include <bits/stdc++.h>
using namespace std;

struct Operation {
    __int128_t sum, mul;
};

int main(){

    __int128_t ans = 0;
    vector<Operation> op;

    string input;
    getline(cin, input);
    stringstream iss(input);
    int value;
    int idx = 0;

    while(iss >> value){
        op.push_back({0, 1});
        op[idx].sum += value;
        op[idx].mul *= value;
        idx++;
    }

    while(getline(cin, input)){
        stringstream iss(input);
        string data;

        for(int i = 0; i < idx; i++){
            iss >> data;

            if(data == "*") ans += op[i].mul;
            else if (data == "+") ans += op[i].sum;
            else {
                value = stoi(data);
                op[i].sum += value;
                op[i].mul *= value;
            }
        }
    }

    cout << (long long) ans << "\n"; // 6172481852142.
    return 0;

}