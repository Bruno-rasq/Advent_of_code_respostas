#include <bits/stdc++.h>
using namespace std;

char      COND;     // identificador de condição (> ou <)
char      OPER;     // identificador de operação (+ ou -)
int32_t   ACC;      // registrador
int32_t   VALUE;    // valor de comparação
int32_t   A;        // variavel A
int32_t   B;        // variavel B

bool COMPARE(char& COND, int32_t VALUE){
    if(COND == '>') return ACC > VALUE;
    return ACC < VALUE;
}

int32_t EXECUTE(int32_t A, int32_t B, char OPER){
    if(OPER == '+') return A + B;
    return A - B;
}

int main(){

    ACC = 2026;
    string input;
    while(getline(cin, input)){

        stringstream iss(input);
        vector<string> data;
        string token;
        while(iss >> token)
            data.push_back(token);

        OPER = data[3][0];

        if(data[2] == "acc")
        {
            A = ACC;
            B = stoi(data[4]);
        }
        else if(data[4] == "acc")
        {
            A = stoi(data[2]);
            B = ACC;
        }

        if(data.size() > 5)
        {
            COMP = data[7][0];
            VALUE = stoi(data[8]);
            if(COMPARE(COMP, VALUE))
                ACC = EXECUTE(A, B, OPER);
        }
        else 
            ACC = EXECUTE(A, B, OPER);
    }

    cout << ACC;
    return 0;
}