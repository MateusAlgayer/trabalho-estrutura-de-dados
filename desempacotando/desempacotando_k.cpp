#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class Node{
    public:
        int value;
        Node* prev;
        Node* next;
        Node(int value, Node* prev, Node* next){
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
        
        void insert(int value){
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

        void append(int value){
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
                printf("%d ", curr->value);
            }
        }

        int p_head(){
            return this->head->value;
        }

        void reverse(){
            // Faz a troca de head <> tail
            Node* tmp = this->head;
            this->head = tail;
            this->tail = tmp;

            // Reverte o prev e next de cada nó
            while(tmp != NULL){
                Node* proximo = tmp->next;
                tmp->next = tmp->prev;
                tmp->prev = proximo;

                tmp = proximo;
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
    int tam, k;
    scanf("%d %d", &tam, &k);

    for(int x = 0; x < tam; x++){
        int val;
        scanf("%d", &val);
        lista->append(val);
    }    

    for(int x = 0; x < k; x++){
        lista->removeLast();
    }

    if(lista->size() == 0){
        printf("PILHA VAZIA");
    } else {
        lista->print();
    }
}