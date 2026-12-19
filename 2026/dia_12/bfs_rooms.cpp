/*

    OBS: como são muitas salas e o mapa é recursivo, criei esse script
    que le as salas suas portas, e atraves de uma busca em largura pre-computar
    para cada sala todas as combinações de entrada/saida e quantos passos precisa
    se dar.

    algumas salas não são possiveis de ir de uma determinada porta ate outra (-1)
*/

#include <bits/stdc++.h>
using namespace std;

struct Coord {
    int x, y;
};

struct Step {
    Coord coord;
    int moves;
};

const int heigth_room = 19;
const int width_room = 19;
const Coord top_door = {0, 9};
const Coord bottom_door = {18, 9};
const Coord left_door = {9, 0};
const Coord right_door = {9, 18};

const vector<pair<int, int>> DELTAS = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};


int BFS(vector<string>& room, int height, int width, Coord start, Coord target){

    queue<Step> queue_steps;
    vector<vector<bool>> visited_coords(height, vector<bool>(width, false));

    queue_steps.push({start, 0});
    visited_coords[start.x][start.y] = true;

    while(!queue_steps.empty()){

        Step current_step = queue_steps.front();
        queue_steps.pop();

        if(current_step.coord.x == target.x && current_step.coord.y == target.y)
            return current_step.moves;

        for(const auto& [dx, dy] : DELTAS){
            int nx = current_step.coord.x + dx;
            int ny = current_step.coord.y + dy;

            if(0 <= nx && nx < height && 0 <= ny && ny < width){
                if(room[nx][ny] == '#') continue;
                if(visited_coords[nx][ny] == true) continue;
                visited_coords[nx][ny] = true;
                queue_steps.push({{nx, ny}, current_step.moves + 1});
            }
        }
    }
    return -1;
}

int main(){


    cout << "sala - top-bottom - left-right - left-top - left-bottom - right-top - right-bottom - right-bottom\n";
    string room_id;
    while(getline(cin, room_id)){

        vector<string> room;
        string input;
        for(size_t i = 0; i < 19; i++){
            getline(cin, input);
            room.push_back(input); 
        }

        const int top_bottom_door = BFS(room, heigth_room, width_room, top_door, bottom_door);
        const int left_right_door = BFS(room, heigth_room, width_room, left_door, right_door);
        const int top_left_door = BFS(room, heigth_room, width_room, top_door, left_door);
        const int top_right_door = BFS(room, heigth_room, width_room, top_door, right_door);
        const int left_bottom_door = BFS(room, heigth_room, width_room, left_door, bottom_door);
        const int right_bottom_door = BFS(room, heigth_room, width_room, right_door, bottom_door);

        vector<int> distances = {
            top_bottom_door, 
            left_right_door, 
            top_left_door, 
            left_bottom_door, 
            top_right_door,
            right_bottom_door
        };
        cout << room_id << " ";
        for(int& dist : distances)
            cout << dist << " ";
        cout << "\n";
    }

    return 0;
}