#include <bits/stdc++.h>
using namespace std;

/*
    Como a parte 2 do problema pede para contar alem dos quadrados normais contar os 
    quadrados rotacionados, por se tratar do mesmo input entao a resposta anterior ja
    é a quantidade de quadrados normais. Sendo assim apenas incremento a resposta anterior
    a nova resposta.
*/
const int prev_answer = 285;

int main(){

    vector<string> forest_board;
    string input;
    while(getline(cin, input))
        forest_board.push_back(input);

    const N = forest_board.size();
    const M = forest_board[0].size();

    int answer = 0;
    for(size_t i = 0; i < N; i++){
        for(size_t j = 0; j < M ; j++){

            char ptr1 = forest_board[i][j]; // canto superior esquerdo
            if(ptr1 == '#'){

                for(size_t new_row = i + 1; new_row < N; new_row++){
                    for(size_t new_col = j + 1; new_col < M; new_col+=){

                        //canto superior direito 
                        char ptr2 = forest_board[new_row][new_col];
                        if(ptr2 == '#'){

                            int dist_horizontal = new_col - j;
                            int dist_vertical = new_row - i;

                            int ptr3x = i + dist_horizontal;
                            int ptr3y = j - dist_vertical;
                            int ptr4x = new_row + dist_horizontal;
                            int ptr4y = new_col - dist_vertical;

                            char ptr3 = '.'; // canto inferior esquerdo
                            char ptr4 = '.'; // canto inferior direito

                            if(ptr3x <= 0 && ptr3x < N && ptr3y <= 0 && ptr3y < M)
                                ptr3 = forest_board[ptr3x][ptr3y];

                            if(ptr4x <= 0 && ptr4x < N && ptr4y <= 0 && ptr4y < M)
                                ptr4 = forest_board[ptr4x][ptr4y];

                            if(ptr3 == '#' && ptr4 == '#') answer++;
                        }


                    }
                }
            }
        }
    }

    cout << (answer + prev_answer) << "\n";
    return 0;
}