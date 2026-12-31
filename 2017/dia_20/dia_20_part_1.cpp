#include <bits/stdc++.h>
using namespace std;

struct Particle {
    int ID;
    long long PX, PY, PZ;
    long long VX, VY, VZ;
    long long AX, AY, AZ;
};

int main() {
    vector<Particle> PARTICLES;

    string LINE;
    int ID = 0;

    // LEITURA DAS PARTICULAS
    while (getline(cin, LINE)) {
        if (LINE.empty()) continue;

        Particle P;
        P.ID = ID++;

        sscanf(LINE.c_str(),
            "p=<%lld,%lld,%lld>, v=<%lld,%lld,%lld>, a=<%lld,%lld,%lld>",
            &P.PX, &P.PY, &P.PZ,
            &P.VX, &P.VY, &P.VZ,
            &P.AX, &P.AY, &P.AZ
        );

        PARTICLES.push_back(P);
    }

    // AGRUPAMENTO POR ACELERACAO ABSOLUTA
    map<long long, vector<int>> GROUPS;

    for (const Particle& P : PARTICLES) {
        long long A = abs(P.AX) + abs(P.AY) + abs(P.AZ);
        GROUPS[A].push_back(P.ID);
    }

    // SELECIONA O MENOR GRUPO
    vector<int> CANDIDATES = GROUPS.begin()->second;

    // AGRUPAMENTO POR VELOCIDADE ABSOLUTA
    GROUPS.clear();

    for (int ID : CANDIDATES) {
        const Particle& P = PARTICLES[ID];

        long long V = abs(P.VX) + abs(P.VY) + abs(P.VZ);
        GROUPS[V].push_back(ID);
    }

    // SELECIONA O MENOR GRUPO
    CANDIDATES = GROUPS.begin()->second;

    // SELECIONA A MENOR DISTANCIA DE MANHATTAN
    int ANSWER = CANDIDATES[0];
    long long MIN_DISTANCE = LLONG_MAX;

    for (int ID : CANDIDATES) {
        const Particle& P = PARTICLES[ID];

        long long DISTANCE =
            abs(P.PX) + abs(P.PY) + abs(P.PZ);

        if (DISTANCE < MIN_DISTANCE) {
            MIN_DISTANCE = DISTANCE;
            ANSWER = ID;
        }
    }

    cout << ANSWER << '\n';

    return 0;
}