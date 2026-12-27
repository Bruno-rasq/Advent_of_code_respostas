#include <bits/stdc++.h>
using namespace std;

struct Scanner_beam { int depth; };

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
        firewall[id] = {depth};
    }

    int delay = 0;
    while(true){

        bool safe = true;
        for(auto& [id, scanner] : firewall){
            int period = 2 * (scanner.depth - 1);

            if((delay + id) % period == 0){
                safe = false;
                break;
            } 
        }

        if(safe) break;
        delay++;
    }

    cout << delay << "\n";
    return 0;
}