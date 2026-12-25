#include <bits/stdc++.h>
using namespace std;

// ADVENT OF CODE 2017 - DIA 10 PART 2

using VEC = vector<int>;

// CADA CARACTER DO INPUT CONVERTIDO PARA SEU CODIGO ASCII
// ADICIONADO AO FINAL -> 17, 31, 73, 47, 23
const VEC ASCII = {
    49,52,44,53,56,44,48,44,49,49,54,44,49,55,57,44,
    49,54,44,49,44,49,48,52,44,50,44,50,53,52,44,49,
    54,55,44,56,54,44,50,53,53,44,53,53,44,49,50,50,
    44,50,52,52,17,31,73,47,23
};

void ROUND_KNOT_HASH(int& idx, int& skp, const VEC& lengths, VEC& list){
    for(int length : lengths){
        size_t left = idx;
        size_t right = (idx + length - 1) % list.size();

        for(int j = 0; j < length / 2; j++){
            int aux = list[left];
            list[left] = list[right];
            list[right] = aux;

            left = (left + 1) % list.size();
            right = (right - 1 + list.size()) % list.size();
        }

        idx = (idx + length + skp) % list.size();
        skp += 1;
    }
}

int main() {

    int idx = 0;
    int skp = 0;

    VEC list;
    for(int i = 0; i < 256; i++)
        list.push_back(i);

    for(int step = 0; step < 64; step++)
        ROUND_KNOT_HASH(idx, skp, ASCII, list);

    int pos = 0;
    VEC XOR_blocks;

    for(int i = 0; i < 16; i++){

        VEC block;
        for(int j = 0; j < 16; j++){
            block.push_back(list[pos]);
            pos++;
        }

        int res = block[0];
        for(int j = 1; j < 16; j++)
            res = res ^ block[j];

        XOR_blocks.push_back(res);
    }

    // CONVERTE CADA ELEMENTO DO HASH DENSO PARA HEXADECIMAL
    string HASH = "";

    for(int& num : XOR_blocks){
        stringstream ss;
        ss << hex << setw(2) << setfill('0') << num;
        HASH += ss.str();
    }

    cout << HASH << "\n";

    return 0;
}