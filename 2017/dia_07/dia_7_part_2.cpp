#include <bits/stdc++.h>
using namespace std;

// ADVENT OF CODE 2017 - DIA 7 PART 2
struct Node {
    string PROGRAM_NAME;
    int WEIGHT;
    vector<string> nexts;
    string parent = "";
};

string FIND_BASE_TREE(unordered_map<string, Node>& DIR){
    for(auto& [program, data] : DIR)
        if(data.parent.empty())
            return program;
    return "";
}

void SET_DIR_TREE(unordered_map<string, Node>& DIR){
    string input;
    while(getline(cin, input)){
        stringstream iss(input);

        string program_name;
        string program_children_name;
        string weight_str;
        string trash;
        int weight;
        vector<string> childrens;

        iss >> program_name >> weight_str;
        weight = stoi(weight_str.substr(1, weight_str.size() - 2));
        iss >> trash; // tenta ler a seta, caso exista

        while(iss >> program_children_name){
            if(program_children_name.back() == ',')
                program_children_name.pop_back();
            childrens.push_back(program_children_name);
        }

        Node current = {program_name, weight, childrens, ""};
        DIR[program_name] = current;
    }

    // REGISTRA OS PARENTS
    for(auto& [program, data] : DIR)
        for(string& child : data.nexts)
            DIR.at(child).parent = program;
}

bool FOUND = false;

int TRAVELING_TREE(unordered_map<string, Node>& DIR, string& program){

    if(DIR.at(program).nexts.empty())
        return DIR.at(program).WEIGHT;

    unordered_map<int, vector<string>> weights;

    int TOTAL_WEIGHT = DIR.at(program).WEIGHT;

    for(string& next : DIR.at(program).nexts) {

        int CHILD_WEIGHT = TRAVELING_TREE(DIR, next);

        weights[CHILD_WEIGHT].push_back(next);
        TOTAL_WEIGHT += CHILD_WEIGHT;
    }

    if(weights.size() > 1 && !FOUND) {

        string WRONG_PROGRAM;
        int CORRECT_WEIGHT = 0;
        int WRONG_TOTAL_WEIGHT = 0;

        for(auto& [weight, programs] : weights) {

            if(programs.size() == 1) {
                WRONG_PROGRAM = programs[0];
                WRONG_TOTAL_WEIGHT = weight;
            }
            else {
                CORRECT_WEIGHT = weight;
            }
        }

        if(!WRONG_PROGRAM.empty()) {

            // VERIFICA SE O DESEQUILÍBRIO ESTÁ DENTRO DO FILHO
            int CHILD_TOTAL = TRAVELING_TREE(DIR, WRONG_PROGRAM);

            // Se já existe um desequilíbrio interno, ele será encontrado
            // pela própria recursão antes de chegar aqui.
            if(FOUND) return TOTAL_WEIGHT;

            // CORRIGE O PESO DO PROGRAMA
            int CORRECTED_WEIGHT =
                DIR.at(WRONG_PROGRAM).WEIGHT +
                (CORRECT_WEIGHT - WRONG_TOTAL_WEIGHT);

            cout << WRONG_PROGRAM << " -> "
                 << CORRECTED_WEIGHT << "\n";

            FOUND = true;
        }
    }

    return TOTAL_WEIGHT;
}

int main() {
    unordered_map<string, Node> DIR; // acesso mais fácil aos nodes

    SET_DIR_TREE(DIR);

    string PROGRAM_ROOT = FIND_BASE_TREE(DIR);

    TRAVELING_TREE(DIR, PROGRAM_ROOT);

    return 0;
}