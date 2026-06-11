#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class Node{
    public:
        char value;
        Node* prev;
        Node* next;
        Node(char value, Node* prev, Node* next){
            this->value = value;
            this->prev = prev;
            this->next = next;
        }
};

class DoubleLinkedList{
    private:
        Node* head;
        Node* tail;
        int count;
    public:
        DoubleLinkedList(){
            this->head = NULL;
            this->tail = NULL;
            this->count = 0;
        }
        
        void insert(char value){
            Node* newhead = new Node(value, NULL, this->head);
            this->count++;
            // Lista vazia
            if(head == NULL){
                this->head = newhead;
                this->tail = newhead;
                return;
            }
            
            this->head->prev = newhead;
            this->head = newhead;
        }

        void append(char value){
            Node* newtail = new Node(value, this->tail, NULL);
            this->count++;
            // Lista vazia
            if(head == NULL){
                this->head = newtail;
                this->tail = newtail;
                return;
            }

            this->tail->next = newtail;
            this->tail = newtail;
        }

        int size(){
            return this->count;
        }

        void print(){
            for(Node* curr = this->head; curr != NULL; curr = curr->next){
                printf("%c", curr->value);
            }
        }

        void removeLast(){
            if (this->count <= 0 || this->tail == NULL || this->head == NULL){
                return;
            }

            Node* tmp = this->tail;
            if(tmp->prev == NULL){
                this->head = NULL;
                this->tail = NULL;
            } else {
                this->tail = tmp->prev;
                this->tail->next = NULL;
            }
            
            this->count--;
            delete tmp;
        }

        void removeFirst(){
            if (this->count <= 0 || this->tail == NULL || this->head == NULL){
                return;
            }

            Node* tmp = this->head;
            if(tmp->next == NULL){
                this->head = NULL;
                this->tail = NULL;
            } else {
                this->head = tmp->next;
                this->head->prev = NULL;
            }
            
            this->count--;
            delete tmp;
        }
};

int main(){
    DoubleLinkedList* lista = new DoubleLinkedList();
    
    char* texto = new char[1000];
    scanf("%s", texto);

    int idx = 0;
    while(texto[idx] != '\0'){
        if(texto[idx] == '#'){
            lista->removeLast();
        } else {
            lista->append(texto[idx]);
        }
        idx++;
    }

    if(lista->size() == 0){
        printf("VAZIO");
    } else {
        lista->print();
    }
}