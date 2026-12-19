#include <bits/stdc++.h>
using namespace std;

int main(){

    int zeros = 0;
    int ptr = 50;

    string input;
    while(cin >> input){

        char cmd = input[0];
        input.erase(0, 1);
        int rotate = stoi(input);

        if(cmd == 'L')
            ptr = (ptr - rotate % 100 + 100) % 100;
        else
            ptr = (ptr + rotate) % 100;

        if(ptr == 0) zeros++;
    }

    cout << zeros << "\n"; // 1040.
    return 0;
}