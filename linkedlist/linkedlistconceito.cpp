#include <stdio.h>
#include <stdlib.h>

class Node{
    public:
        int value;
        Node* next;
        Node(int value, Node* next){
            this->value = value;
            this->next = next;
        }
};

Node* crialista(){
    Node* root = new Node(0, NULL);
    
    Node* curr = root;
    for(int x = 1; x < 10; x++){
        curr->next = new Node(x, NULL);
        curr = curr->next;
    }

    return root;
}

Node* crialistareversa(){
    Node* curr = NULL;
    for(int x = 0; x < 10; x++){
        curr = new Node(x, curr);
    }

    return curr;
}

Node* revertelistainplace(Node* no){
    Node* curr = no;
    Node* next = NULL;
    while(curr != NULL){
        Node* proximo = curr->next;
        curr->next = next;
        next = curr;
        curr = proximo;
    }

    return next;
}

void printlista(Node* lista){
    for(Node* curr = lista; curr != NULL; curr = curr->next){
        printf("%d\n", curr->value);
    }
}

int main(){
    printf("Lista normal\n");
    Node* root = crialista();
    printlista(root);
    
    printf("Lista com inserção no início\n");
    Node* rootreversa = crialistareversa();
    printlista(rootreversa);

    printf("Reversão in-place\n");
    Node* reversainplace = revertelistainplace(crialista());
    printlista(reversainplace);

    return 0;
}