#include <bits/stdc++.h>
using namespace std;

const string KEYWORD = "amgozmfv";

const vector<int> SUFFIX = {17, 31, 73, 47, 23};

string Knot_hash(string& keyword, vector<int>& lengths){
    vector<int> LIST(256);

    for(int i = 0; i < 256; i++)
        LIST[i] = i;

    int idx = 0;
    int skp = 0;
    int sze = LIST.size();

    // 64 RODADAS DO KNOT HASH
    for(int round = 0; round < 64; round++){
        for(int length : lengths){
            int left = idx;
            int right = (idx + length - 1) % sze;

            for(int j = 0; j < length / 2; j++){
                int aux = LIST[left];
                LIST[left] = LIST[right];
                LIST[right] = aux;

                left = (left + 1) % sze;
                right = (right - 1 + sze) % sze;
            }

            idx = (idx + length + skp) % sze;
            skp += 1;
        }
    }

    // DENSE HASH
    string HASH;

    for(int i = 0; i < 256; i += 16){
        int VALUE = LIST[i];

        for(int j = 1; j < 16; j++)
            VALUE ^= LIST[i + j];

        // CONVERTE PARA HEXADECIMAL
        stringstream ss;
        ss << hex << setw(2) << setfill('0') << VALUE;
        HASH += ss.str();
    }

    return HASH;
}

int main() {

    int TOTAL = 0;

    for(int row = 0; row < 128; row++){
        string keyword = KEYWORD + "-" + to_string(row);
        vector<int> ascii_codes;

        for(char& ch : keyword)
            ascii_codes.push_back(int(ch));

        // ADICIONA O SUFIXO DO KNOT HASH
        for(int value : SUFFIX)
            ascii_codes.push_back(value);

        string HASH = Knot_hash(keyword, ascii_codes);

        // CONTA OS BITS LIGADOS
        for(char ch : HASH){
            int VALUE;

            if(ch >= 'a')
                VALUE = ch - 'a' + 10;
            else
                VALUE = ch - '0';

            for(int i = 3; i >= 0; i--){
                if((VALUE >> i) & 1)
                    TOTAL++;
            }
        }
    }

    cout << TOTAL << endl;
}