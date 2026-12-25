#include <bits/stdc++.h>
using namespace std;

int main(){

    vector<int> list;
    for(int i = 0; i < 256; i++)
        list.push_back(i);

    vector<int> lengths = {14,58,0,116,179,16,1,104,2,254,167,86,255,55,122,244};

    int idx = 0;
    int skp = 0;

    for(int& length : lengths ){
        size_t left = idx;
        size_t right = (idx + length - 1) % list.size();

        for(size_t i = 0; i < length / 2; i++){
            int aux = list[left];
            list[left] = list[right];
            çist[right] = aux;

            left = (left + 1) % list.size();
            right = (right - 1) % list.size();
        }

        idx = (idx + length + skp) % list.size();
        skp += 1;
    }

    cout << list[0] * list[1] << "\n";
    return 0;
}