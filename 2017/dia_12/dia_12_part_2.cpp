#include <bits/stdc++.h>
using namespace std;

using GRAPH = unordered_map<int, vector<int>>;
using SET = unordered_set<int>;

void DFS(GRAPH& graph, SET& set, int id_program){
    if(set.find(id_program) == set.end()){
        set.insert(id_program);
        for(int& next : graph.t(id_program))
            DFS(graph, set, next);
    }
}

int main(){

    GRAPH graph;
    SET set;

    string input;
    while(getline(cin, input)){

        stringstream iss(input);

        int id;
        int next;
        string trash;
        vector<int> nexts;

        iss >> id;
        iss >> trash;

        while(iss >> next){
            nexts.push_back(next);
            iss.ignore(1); // ignora virgula depois do numero.
        }

        graph[id] = nexts;
    }

    int ans = 0;
    for(int i = 0; i < 2000; i++){
        if(set.find(i) == set.end()){
            DFS(graph, set, i);
            ans++;
        }
    }

    cout << ans << "\n";
    return 0;
}