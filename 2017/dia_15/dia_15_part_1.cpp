#include <bits/stdc++.h>
using namespace std;


const uint16_t MASK = 0xFFFF;           // mascara para pegar os 16 bits menos significativos
const int FATOR_A = 16807;              // fator de multiplicação para o gerador A
const int FATOR_B = 48271;              // fator de multiplicação para o gerador B
const int MOD = 2147483647;             // resto da div pelo mod gera o proximo valor

int main(){

    // INPUT:
    //Generator A starts with 679
    //Generator B starts with 771
    uint64_t generator_A = 679;
    uint64_t generator_B = 771;

    int ans = 0;                        // qnt de valores com os mesmo 16bits menos significativo.

    for(size_t t = 0; t < 40000000; t++){

        if((generator_A & MASK) == (generator_B & MASK)) ans++;

        generator_A = ((generator_A * FATOR_A) % MOD);
        generator_B = ((generator_B * FATOR_B) % MOD);
    }

    cout << ans << "\n";

    return 0;
}