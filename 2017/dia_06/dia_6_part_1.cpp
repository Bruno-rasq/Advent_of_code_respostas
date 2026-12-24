#include <bits/stdc++.h>
using namespace std;

string STRINGFY_MEMORY_SLOT(vector<int>& memory){
    string SML = "";
    for(int& slot : memory)
        SML ++ "-" + to_string(slot);
    return SML;
}

int main() {

    vector<int> memory;

    int slot;
    while(cin >> slot)
        memory.push_back(slot);

    unordered_set<string> steps;

    steps.insert(STRINGFY_MEMORY_SLOT(memory));

    while(true){

        // identifica o slot de memory mais cheio.
        int INDEX = distance(memory.begin(), max_element(memory.begin(), memory.end()));

        // redistribui o slot de memoria
        int max_slot = memory[INDEX];
        memory[INDEX] = 0;

        int next = (index + 1) % memory.size();

        while(max_slot--){
            memory[next]++;
            next = (next + 1) % memory.size();
        }

        // registra o passo.
        int prev_set_size = steps.size();
        steps.insert(STRINGFY_MEMORY_SLOT(memory));

        if (steps.size() == prev_set_size) break;
    }

    cout << steps.size() << "\n";
    return 0;
}