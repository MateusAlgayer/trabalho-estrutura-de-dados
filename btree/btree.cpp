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

    public:
        BinTree(){
            this->root = NULL;
        }

        void add(int x){
            if (this->root == NULL){
                this->root = new BinTreePage(x, 0);
                this->saveMermaidToMarkdown("BinTree.md", "insercao do valor " + std::to_string(x));
                return;
            }

            BinTreePage* curr = this->root;
            this->root->createPage(x);
            this->saveMermaidToMarkdown("BinTree.md", "insercao do valor " + std::to_string(x));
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

    arvore->add(30);
    arvore->add(20);
    arvore->add(10);
    arvore->add(25);
    arvore->add(40);
    arvore->add(50);
    arvore->add(22);
    arvore->add(5);


    arvore->print();

    BinTreePage* no = arvore->find(5);

    if (no != NULL){
        printf("Encontrado");
    } else {
        printf("N Encontrado");
    }
}