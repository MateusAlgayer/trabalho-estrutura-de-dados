#include <stdio.h>
#include <stdlib.h>
#include <fstream>
#include <string>

class BinTreePage{
    private:
        bool leaf;
        int depth;
        
        void createPageInternal(int x){
            if (this->isLeft(x)){
                this->left = new BinTreePage(x, depth+1);
            } else {
                this->right = new BinTreePage(x, depth+1);
            }
            this->leaf = false;
        }

        bool isLeft(int x){
            return x < this->value;
        }
    public:
        int value;
        BinTreePage* left;
        BinTreePage* right;

        BinTreePage(int value, int depth){
            this->value = value;
            this->depth = depth;
            this->leaf = true;
            this->left = NULL;
            this->right = NULL;
        }

        bool hasSpaceFor(int x){
            if (this->isLeft(x)){
                return this->left == NULL;
            } else {
                return this->right == NULL;
            }
        }

        void createPage(int x){
            if(this->hasSpaceFor(x)){
                createPageInternal(x);
                return;
            }

            if(this->isLeft(x)){
                this->left->createPage(x);
            } else {
                this->right->createPage(x);
            }
        }

        void printOrder(){
            if (this->left != NULL){
                this->left->printOrder();
            }
            
            printf("%*d\n", this->depth*2, this->value);

            if(this->right != NULL) {
                this->right->printOrder();
            }
        }
};

class BinTree{
    private:
        BinTreePage* root;

        int heightInternal(BinTreePage* page){
            if(page == NULL){
                return 0;
            }

            int leftHeight = heightInternal(page->left);
            int rightHeight = heightInternal(page->right);

            if (leftHeight > rightHeight){
                return leftHeight+1;
            } else {
                return rightHeight+1;
            }
        }

        BinTreePage* findInternal(int x, BinTreePage* page){
            if (page == NULL){
                return NULL;
            }

            if (page->value == x){
                return page;
            }

            if (x < page->value){
                return findInternal(x, page->left);
            } else {
                return findInternal(x, page->right);
            }
        }

        BinTreePage* reindexInternal(BinTreePage* curr){
            if (curr == NULL){
                return NULL;
            }

            curr->left = reindexInternal(curr->left);
            curr->right = reindexInternal(curr->right);

            int currFactor = getBalanceFactor(curr);
            if(currFactor == 2){
                int leftFactor = getBalanceFactor(curr->left);
                if(leftFactor == 1){
                    curr=r_rotation(curr);
                } else {
                    curr=LR_rotation(curr);
                }
            } else if (currFactor == -2){
                int rightFactor = getBalanceFactor(curr->left);
                if(rightFactor == 1){
                    curr=RL_rotation(curr);
                } else {
                    curr=l_rotation(curr);
                }
            }

            return curr;
        }
        
        int getBalanceFactor(BinTreePage *curr)
        {
            if (curr == NULL){
                return 0;
            }

            int leftHeight = this->heightInternal(curr->left);
            int rightHeight = this->heightInternal(curr->right);
            return rightHeight - leftHeight;
        }

        BinTreePage* l_rotation(BinTreePage* target){
            if(target == NULL){
                return NULL;
            }
            
            BinTreePage* x=target->right;
            if(x == NULL){
                return target;
            }


            target->right = x->left;
            x->left = target;

            return x;
        }

        BinTreePage* r_rotation(BinTreePage* target){
            if(target == NULL){
                return NULL;
            }
            
            BinTreePage* x=target->left;
            if(x == NULL){
                return target;
            }

            target->left = x->right;
            x->right = target;

            return x;
        }

        BinTreePage* LR_rotation(BinTreePage* target){
            target->left = l_rotation(target->left);
            return r_rotation(target);
        }

        BinTreePage* RL_rotation(BinTreePage* target){
            target->right = r_rotation(target->right);
            return l_rotation(target);
        }

    public:
        BinTree(){
            this->root = NULL;
        }

        void add(int x){
            if (this->root == NULL){
                this->root = new BinTreePage(x, 0);
                return;
            }

            this->root->createPage(x);
            saveMermaidToMarkdown("AVLTree.md", "insercao do valor " + std::to_string(x));
            this->root = reindexInternal(this->root);
        }

        int height(){
            return this->heightInternal(this->root);
        }

        BinTreePage* find(int x){
            return this->findInternal(x, this->root);
        }

        void print(){
            this->root->printOrder();
        }

        void toMermaidRec(BinTreePage* curr, std::ofstream& file) {
            if (curr == NULL) return;

            file << "    " << curr->value << "\n";
            
            // Conecta com o filho da esquerda
            if (curr->left != NULL) {
                file << "    " << curr->value << " --> " << curr->left->value << "\n";
                toMermaidRec(curr->left, file);
            } else {
                file << "    nilL" << curr->value << "[nil]:::nil\n";
                file << "    " << curr->value << " --> nilL" << curr->value << "\n";
            }

            // Conecta com o filho da direita
            if (curr->right != NULL) {
                file << "    " << curr->value << " --> " << curr->right->value << "\n";
                toMermaidRec(curr->right, file);
            } else {
                file << "    nilR" << curr->value << "[nil]:::nil\n";
                file << "    " << curr->value << " --> nilR" << curr->value << "\n";
            }
        }

        void saveMermaidToMarkdown(const std::string& filename, const std::string& action) {
            std::ofstream file(filename, std::ios::app);

            if (!file.is_open()) {
                printf("Erro ao criar ou abrir o arquivo %s\n", filename.c_str());
                return;
            }

            file << "# Estrutura da Árvore Binária " << action << "\n\n";
            file << "```mermaid\n";
            file << "graph TD\n";

            if (root == NULL) {
                file << "    vazia[Árvore Vazia]\n";
            } else {
                toMermaidRec(this->root, file);
            }

            // Definições de classes CSS para renderização do Mermaid
            file << "    classDef nil fill:#ddd,stroke:#aaa,color:#555,stroke-dasharray: 5 5;\n";
            file << "```\n";

            file.close();
            printf("Arquivo '%s' gerado com sucesso!\n", filename.c_str());
        }
};

int main(){
    BinTree* arvore = new BinTree();

    arvore->add(9);
    arvore->add(5);
    arvore->add(2);
    arvore->add(3);
    arvore->add(4);
    arvore->add(7);

    arvore->print();

    BinTreePage* no = arvore->find(5);

    if (no != NULL){
        printf("Encontrado");
    } else {
        printf("N Encontrado");
    }

    printf("\n%d", arvore->height());
}