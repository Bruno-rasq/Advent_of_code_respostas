#include <bits/stdc++.h>
using namespace std;

int main(){

    int pos = 0;
    int ans = 0;
    int size = 1;

    for(size_t step = 1; step <= 50000000; step++){

        pos = (pos + 363) % size + 1;
        size++;

        if(pos == 1)
            ans = step;

    }

    cout << ans << "\n";
    return 0;
}