#include <bits/stdc++.h>
using namespace std;

struct Node {
    int value;
    Node* next;
};

int main(){

    Node* head = new Node;
    head->value = 0;
    head->next = head;

    Node* current = head;

    for(size_t step = 0; step < 2017; step++){

        for(size_t i = 0; i < 363; i++){
            current = current->next;
        }

        Node* newnode = new Node;
        newnode->value = step + 1;
        newnode->next = current->next;
        current->next = newnode;
        current = current-> next;
    }

    cout << current->next->value << "\n";
    return 0;
}