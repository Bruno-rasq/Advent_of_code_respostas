#include <bits/stdc++.h>
using namespace std;

const string KEYWORD = "amgozmfv";

const vector<int> SUFFIX = {17, 31, 73, 47, 23};

const vector<pair<int, int>> DELTAS = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};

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

vector<vector<int>> SETGRID(){
    vector<vector<int>> GRID(128, vector<int>(128, 0));

    for(int row = 0; row < 128; row++){
        string keyword = KEYWORD + "-" + to_string(row);
        vector<int> ascii_codes;

        for(char& ch : keyword)
            ascii_codes.push_back(int(ch));

        // ADICIONA O SUFIXO DO KNOT HASH
        for(int value : SUFFIX)
            ascii_codes.push_back(value);

        string HASH = Knot_hash(keyword, ascii_codes);

        int col = 0;

        for(char ch : HASH){
            int VALUE;

            if(ch >= 'a')
                VALUE = ch - 'a' + 10;
            else
                VALUE = ch - '0';

            // EXTRAI OS 4 BITS, DO MAIS SIGNIFICATIVO AO MENOS
            for(int i = 3; i >= 0; i--){
                GRID[row][col] = (VALUE >> i) & 1;
                col++;
            }
        }
    }

    return GRID;
}

int main() {

    vector<vector<int>> GRID = SETGRID();
    vector<vector<bool>> VIS(128, vector<bool>(128, false));

    int islands = 0;

    for(int row = 0; row < 128; row++){
        for(int col = 0; col < 128; col++){
            if(GRID[row][col] == 1 && !VIS[row][col]){

                islands++;
                queue<pair<int, int>> q;
                q.push({row, col});
                VIS[row][col] = true;

                while(!q.empty()){
                    pair<int, int> curr = q.front();
                    q.pop();

                    for(auto& [dx, dy] : DELTAS){
                        int nx = curr.first + dx;
                        int ny = curr.second + dy;

                        if(nx >= 0 && nx < 128 && ny >= 0 && ny < 128){
                            if(GRID[nx][ny] == 1 && !VIS[nx][ny]){
                                VIS[nx][ny] = true;
                                q.push({nx, ny});
                            }
                        }
                    }
                }
            }
        }
    }

    cout << islands << "\n";
    return 0;
}