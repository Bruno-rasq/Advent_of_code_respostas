#include <iostream>
using namespace std;

int main(){

    // Cores: red(r), orange(o), yellow(y), green(g), blue(b), violet(v)
    const string PATH = "roygbv";

    string instructions;
    getline(cin, instructions);

    int dist = 0;
    int pos = 0;
    int ans = 0;

    for(const char& next : instructions){
        do {
            pos = (pos + 1) % 6;
            dist++;
        } while(PATH[pos] != next);

        ans += dist;
        dist = 0;
    }

    cout << ans << "\n";
    return 0;
}