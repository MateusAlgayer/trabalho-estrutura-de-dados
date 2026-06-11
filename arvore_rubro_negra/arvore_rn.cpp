#include <stdio.h>
#include <stdlib.h>
#include <fstream>
#define VERMELHO 1
#define PRETO 0


class BinTreePage{
    public:
        int value;
        BinTreePage* left;
        BinTreePage* right;
        int depth;
        int cor;

        BinTreePage(int value, int depth){
            this->value = value;
            this->depth = depth;
            this->left = NULL;
            this->right = NULL;
            this->cor = VERMELHO;
        }
};

class ArvoreRubroNegra{
    private:
        BinTreePage* root;

        void printOrderRec(BinTreePage* curr){
            if (curr->left != NULL){
                printOrderRec(curr->left);
            }
            
            printf("%*d\n", curr->depth*2, curr->value);

            if(curr->right != NULL) {
                printOrderRec(curr->right);
            }
        }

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

        BinTreePage* createPageRec(BinTreePage* curr, int value, int depth){
            if (curr == NULL){
                return new BinTreePage(value, depth);
            }

            if (value < curr->value){
                curr->left = createPageRec(curr->left, value, depth + 1);
            } else {
                curr->right = createPageRec(curr->right, value, depth + 1);
            }

            if (ehVermelho(curr->right) && !ehVermelho(curr->left)){
                curr = l_rotation(curr);
            }

            if(ehVermelho(curr->left) && ehVermelho(curr->left->left)){
                curr = r_rotation(curr);
            }

            if(ehVermelho(curr->left) && ehVermelho(curr->right)){
                sobeVermelho(curr);
            }

            return curr;
        }

        void toMermaidRec(BinTreePage* curr, std::ofstream& file) {
            if (curr == NULL) return;

            // Define o estilo do nó com base na cor
            if (curr->cor == VERMELHO) {
                file << "    " << curr->value << ":::vermelho\n";
            } else {
                file << "    " << curr->value << ":::preto\n";
            }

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

    public:
        ArvoreRubroNegra(){
            this->root = NULL;
        }

        bool ehVermelho(BinTreePage* no){
            if (no == NULL || no->cor == PRETO) {
                return false;
            } else {
                return true;
            }
        }

        void sobeVermelho(BinTreePage* no){
            no->cor = VERMELHO;
            no->left->cor = PRETO;
            no->right->cor = PRETO;
        }

        BinTreePage* l_rotation(BinTreePage* target){
            BinTreePage* x=target->right;
            target->right = x->left;
            x->left = target;
            x->cor = x->left->cor;
            x->left->cor = VERMELHO;

            return x;
        }

        BinTreePage* r_rotation(BinTreePage* target){
            BinTreePage* x=target->left;
            target->left = x->right;
            x->right = target;
            x->cor = x->right->cor;
            x->right->cor = VERMELHO;

            return x;
        }

        void add(int x){
            if (root == NULL){
                root = new BinTreePage(x, 0);
                root->cor = PRETO;
                return;
            }

            root = createPageRec(this->root, x, 0);
            root->cor = PRETO;
        }

        int height(){
            return this->heightInternal(this->root);
        }

        BinTreePage* find(int x){
            return this->findInternal(x, this->root);
        }

        void print(){
            if(root == NULL){
                printf("Arvore vazia");
                return;
            }

            printOrderRec(this->root);
        }

        void toMermaidRec(BinTreePage* curr, std::ofstream& file) {
            if (curr == NULL) return;

            // Define o estilo do nó com base na cor
            if (curr->cor == VERMELHO) {
                file << "    " << curr->value << ":::vermelho\n";
            } else {
                file << "    " << curr->value << ":::preto\n";
            }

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

        void saveMermaidToMarkdown(const std::string& filename) {
            std::ofstream file(filename);

            if (!file.is_open()) {
                printf("Erro ao criar ou abrir o arquivo %s\n", filename.c_str());
                return;
            }

            file << "# Estrutura da Árvore Rubro-Negra\n\n";
            file << "```mermaid\n";
            file << "graph TD\n";

            if (root == NULL) {
                file << "    vazia[Árvore Vazia]\n";
            } else {
                toMermaidRec(this->root, file);
            }

            // Definições de classes CSS para renderização do Mermaid
            file << "\n    classDef preto fill:#2c3e50,stroke:#000,stroke-width:2px,color:#fff;\n";
            file << "    classDef vermelho fill:#e74c3c,stroke:#000,stroke-width:2px,color:#fff;\n";
            file << "    classDef nil fill:#ddd,stroke:#aaa,color:#555,stroke-dasharray: 5 5;\n";
            file << "```\n";

            file.close();
            printf("Arquivo '%s' gerado com sucesso!\n", filename.c_str());
        }
};

int main(){
    ArvoreRubroNegra* arvore = new ArvoreRubroNegra();

    arvore->add(5);
    arvore->add(7);
    arvore->add(8);
    arvore->add(1);
    arvore->add(0);
    arvore->add(4);
    arvore->add(6);

    arvore->saveMermaidToMarkdown("mermaid.md");

    BinTreePage* no = arvore->find(5);

    if (no != NULL){
        printf("Encontrado");
    } else {
        printf("N Encontrado");
    }
}