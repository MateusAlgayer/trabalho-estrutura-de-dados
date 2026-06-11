#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class Cliente
{
private:
    int getclassinteger()
    {
        switch (this->classe)
        {
        case 'P':
            return 2;
        case 'X':
            return 1;
        case 'E':
            return 0;
        default:
            return -1;
        }
    }

public:
    char nome[255];
    int idade;
    char classe;

    bool isMaiorIdade()
    {
        return this->idade >= 60;
    }

    // 1 this é maior
    // 0 igual
    // -1 outro é maior
    int compara(Cliente *outro)
    {
        // Classe de Voo: Primeira Classe (P) > Executiva (X) > Econômica (E).
        if (this->classe != outro->classe)
        {
            if (this->getclassinteger() > outro->getclassinteger())
            {
                return 1;
            }
            else
            {
                return -1;
            }
        }

        if (this->isMaiorIdade() != outro->isMaiorIdade())
        {
            if (this->isMaiorIdade())
            {
                return 1;
            }
            else
            {
                return -1;
            }
        }

        int res = strcmp(this->nome, outro->nome);
        if (res > 0)
        {
            return -1;
        }
        else if (res < 0)
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }
};

void swap(Cliente *vetor, int x, int y)
{
    Cliente tmp = vetor[x];
    vetor[x] = vetor[y];
    vetor[y] = tmp;
}

void ordena(Cliente *vetor, int tam)
{
    for (int x = 0; x < tam; x++)
    {
        int menor = x;
        for (int y = x; y < tam; y++)
        {
            if (vetor[menor].compara(&vetor[y]) < 0)
            {
                menor = y;
            }
        }

        if (x != menor)
        {
            swap(vetor, x, menor);
        }
    }
}

int main()
{
    int tam = 5;
    scanf("%d", &tam);

    Cliente *vetor = new Cliente[tam];
    for(int i = 0; i < tam; i++){
        scanf("%s %d %s", vetor[i].nome, &vetor[i].idade, &vetor[i].classe);
    }
    
    ordena(vetor, tam);

    for (int i = 0; i < tam; i++)
    {
        printf("%s\n", vetor[i].nome);
    }

    return 0;
}