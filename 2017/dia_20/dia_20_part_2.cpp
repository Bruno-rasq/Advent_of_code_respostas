#include <bits/stdc++.h>
using namespace std;

struct Particle {
    int ID;
    long long PX, PY, PZ;
    long long VX, VY, VZ;
    long long AX, AY, AZ;
    bool destroyed = false;
};

void LOADING_PARTICLES_DATA(vector<Particle>& PARTICLES){
    string LINE;
    int ID = 0;

    regex num_re(R"(-?\d+)");

    while (getline(cin, LINE)) {
        if (LINE.empty()) continue;

        vector<long long> VALUES;

        for (sregex_iterator it(LINE.begin(), LINE.end(), num_re), end; it != end; ++it) {
            VALUES.push_back(stoll(it->str()));
        }

        if (VALUES.size() != 9) continue;

        Particle P;
        P.ID = ID++;

        P.PX = VALUES[0];
        P.PY = VALUES[1];
        P.PZ = VALUES[2];

        P.VX = VALUES[3];
        P.VY = VALUES[4];
        P.VZ = VALUES[5];

        P.AX = VALUES[6];
        P.AY = VALUES[7];
        P.AZ = VALUES[8];

        PARTICLES.push_back(P);
    }
}


int main() {

    vector<Particle> PARTICLES;

    LOADING_PARTICLES_DATA(PARTICLES);

    int no_collision_ticks = 0;

    for(int temp = 0; temp < 10000 && no_collision_ticks < 200; temp++){

        unordered_map<string, vector<int>> SPACE;

        for(int i = 0; i < (int)PARTICLES.size(); i++){

            Particle& P = PARTICLES[i];

            if(P.destroyed == true) continue;

            P.VX += P.AX;
            P.VY += P.AY;
            P.VZ += P.AZ;

            P.PX += P.VX;
            P.PY += P.VY;
            P.PZ += P.VZ;

            string pos = to_string(P.PX) + "," + to_string(P.PY) + "," + to_string(P.PZ);

            SPACE[pos].push_back(i);
        }

        // verifica para cada espaço ocupado quantas particulas ha, e add para remoção.
        bool collided = false;
        for(auto& [coord, particles] : SPACE){
            if(particles.size() > 1){
                collided = true;
                for(int id : particles){
                    PARTICLES[id].destroyed = true;
                }
            }
        }

        no_collision_ticks = collided ? 0 : no_collision_ticks + 1;

    }

    int ans = 0;
    for(Particle& P : PARTICLES){
        if(!P.destroyed) ans++;
    }

    cout << ans << "\n";
    return 0;
}