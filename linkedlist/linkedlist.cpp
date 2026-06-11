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

class LinkedList{
    private:
        Node* head;
        Node* tail;
        int count;
    public:
        LinkedList(){
            this->head = NULL;
            this->tail = NULL;
            this->count = 0;
        }
        
        void insert(int value){
            Node* no = new Node(value, this->head);
            this->count++;
            // Lista vazia
            if(head == NULL){
                this->head = no;
                this->tail = no;
                return;
            }
            
            this->head = no;
        }

        void append(int value){
            Node* no = new Node(value, NULL);
            this->count++;

            // Lista vazia
            if(head == NULL){
                this->head = no;
                this->tail = no;
                return;
            }

            this->tail->next = no;
            this->tail = no;
        }

        int size(){
            return this->count;
        }

        void debugprintNext(){
            printf("==========================\n");
            for(Node* curr = this->head; curr != NULL; curr = curr->next){
                printf("%d\n", curr->value);
            }
            printf("==========================\n");
        }

        void reverse(){
            // Faz a troca de head <> tail
            Node* curr = this->head;
            this->head = tail;
            this->tail = curr;

            // Reverte a lista in-place
            Node* next = NULL;
            while(curr != NULL){
                Node* proximo = curr->next;
                curr->next = next;
                next = curr;
                curr = proximo;
            }
        }

        void remove(int x){
            Node* l_node_read = NULL;
            for(Node* curr = this->head; curr != NULL; curr = curr->next){
                if(curr->value != x){
                    l_node_read = curr;
                    continue;
                }
                
                if(l_node_read == NULL){
                    this->head = curr->next;
                } else {
                    l_node_read->next = curr->next;   
                }

                if(curr->next == NULL){
                    this->tail = l_node_read;
                } else {
                    delete curr;
                }

                this->count--;
                break;
            } 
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
};

int main(){
    LinkedList* lista = new LinkedList();
    int tam;
    scanf("%d", &tam);

    for(int x = 0; x < tam; x++){
        int val;
        scanf("%d", &val);
        lista->append(val);
    }

    int n_remove;
    scanf("%d", &n_remove);

    lista->remove(n_remove);

    lista->print();
}