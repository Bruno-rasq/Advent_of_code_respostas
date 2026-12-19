#include <bits/stdc++.h>
using namespace std;

int main(){

    int ans = 0;
    int ptr = 50;

    string input;
    while(cin >> input){

        char left_right = input[0];
        input.erase(0, 1);
        int graus = stoi(input);

        int left = ptr;

        if(left_right == 'R'){
            ptr = (ptr + graus) % 100;
            ans += (left + graus) / 100;
        }
        else {
            ptr = (ptr - graus % 100 + 100) % 100;
            ans += (graus + (100 - left) % 100) / 100;
        }
    }

    cout << ans << "\n"; // 6027
    return 0;
}