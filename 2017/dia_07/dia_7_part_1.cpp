#include <bits/stdc++.h>
using namespace std;

struct Node {
    string PROGRAM_NAME;
    string PARENT_NAME = "";
    uint16_t WEIGHT;
    vector<string> NEXTS;
};

string FIND_BASE_TREE(unordered_map<string, Node>& dir){
    for(auto& [program, data]: dir)
        if(data.PARENT_NAME.empty())
            return program;
    return "";
}

int main(){

    unordered_map<string, Node> dir;

    string input;
    while(getline(cin, input)){
        stringstream iss(input);

        string program_name;
        string program_children_name;
        string str_weight;
        string trash;
        uint16_t weight;
        vector<string> nexts;

        iss >> program_name >> str_weight;

        weight = stoi(str_weight.substr(1, str_weight.size() - 2));

        iss >> trash;

        while(iss >> program_children_name){
            if(program_children_name.back() == ',')
                program_children_name.pop_back();
            nexts.push_back(program_children_name);
        }

        Node current = {program_name, "", weight, nexts};
        dir[program_name] = current;
    }

    for(auto& [program, data] : dir)
        for(string& children : data.nexts)
            dir.at(children).PARENT_NAME = program;

    cout << FIND_BASE_TREE(dir) << "\n";
    return 0;
}