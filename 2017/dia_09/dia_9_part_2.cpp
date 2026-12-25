#include <bits/stdc++.h>
using namespace std;

int DFS(int& res, string& stream_characters, int index, int level){

    while(index < stream_characters.size()){

        // todo char ! faz o program ignorar o proximo
        if(stream_characters[index] == '!'){
            index += 2;
            continue;
        }

        // dentro de <> o programa considera lixo e não deve ser contabilizado.
        if(stream_characters[index] == '<'){
            index++;
            while(index < stream_characters.size() && stream_characters[index] != '>'){
                if (stream_characters[index] == '!'){
                    index += 2;
                } else {
                    index += 1;
                    res++;
                }
            }
            index++;
            continue;
        }

        if(stream_characters[index] == '{')
            index = DFS(res, stream_characters, index + 1, level + 1);

        else if(stream_characters[index] == '}'){
            // res += level;
            return index + 1;
        }

        else  index++;
    }
    return index;
}

int main(){

    string stream_characters;
    while(getline(cin, stream_characters)){

        int res = 0;
        int index = DFS(res, stream_characters, 0, 0);

        cout << res << "\n";
    }

    return 0;
}