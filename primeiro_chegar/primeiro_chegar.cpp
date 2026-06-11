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

        void debugprintNext(){
            printf("===========next===========\n");
            for(Node* curr = this->head; curr != NULL; curr = curr->next){
                printf("%d\n", curr->value);
            }
            printf("==========================\n");
        }

        void debugprintPrev(){
            printf("===========prev===========\n");
            for(Node* curr = this->tail; curr != NULL; curr = curr->prev){
                printf("%d\n", curr->value);
            }
            printf("==========================\n");
        }

        void print(){
            if (this->count <= 0 || this->tail == NULL || this->head == NULL){
                printf("LISTA VAZIA");
                return;
            }
            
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
    int n_oper;
    scanf("%d", &n_oper);

    for(int x = 0; x < n_oper; x++){
        char* oper = new char[6];
        int n;
        scanf("%s %d", oper, &n);

        if(strcmp(oper, "FRENTE") == 0){
            if(lista->size() == 0){
                printf("FILA VAZIA\n");
            } else {
                printf("%d\n", lista->p_head());
            }
        } else if (strcmp(oper, "SAI") == 0){
            lista->removeFirst();
        } else if (strcmp(oper, "ENTRA") == 0){
            lista->append(n);
        }

        delete oper;
        oper = NULL;
    }    
}