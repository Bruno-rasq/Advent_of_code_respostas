#include <bits/stdc++.h>
using namespace std;

struct Scanner_beam  {
    int sense;          // 0 DOWN -- 1 UP
    int nivel;          // nivel a depender da profundidade da coluna.
    int depth;          // profundidade da coluna.

    void UPDATE() {
        if(sense == 1){
            nivel++;
            if(nivel >= depth){
                nivel -= 2;
                sense = 0;
                return;
            }
        }
        if(sense == 0){
            nivel--;
            if(nivel < 0){
                nivel += 2;
                sense = 1;
                return;
            }
        }
    }     
};

void PICOSECOND(unordered_map<int, Scanner_beam>& firewall){
    for(auto& [id, scanner] : firewall){
        scanner.UPDATE();
    }
}

int main(){

    unordered_map<int, Scanner_beam> firewall;

    string input;
    while(getline(cin, input)){
        stringstream iss(input);
        int id;
        int depth;

        iss >> id;
        iss.ignore(1);
        iss >> depth;

        firewall[id] = {0, 0, depth};
    }

    int ans = 0;
    for(size_t i = 0; i < 100; i++){

        if(firewall.find(i) != firewall.end())
            if(firewall.at(i).nivel == 0)
                ans += (i * firewall.at(i).depth);
        PICOSECOND(firewall);
    }

    cout << ans << "\n";
    return 0;
}