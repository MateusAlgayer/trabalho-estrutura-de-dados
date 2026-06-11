#include <stdlib.h>
#include <stdio.h>

class HeapMax
{
private:
    void reorder_up()
    {
        int idx = tam - 1;
        do
        {
            int pai = (idx - 1) / 2;

            if (vetor[idx] <= vetor[pai])
            {
                break;
            }

            int swap = vetor[idx];
            vetor[idx] = vetor[pai];
            vetor[pai] = swap;
            idx = pai;
        } while (idx > 0);
    }

    void reorder_down()
    {
        int indice = 0;
        while ((indice * 2 + 1) < tam)
        {
            int f1 = indice * 2 + 1;
            int f2 = indice * 2 + 2;

            int indice_max = f1;

            if (f2 < tam && vetor[f2] > vetor[f1])
            {
                indice_max = f2;
            }

            if (vetor[indice_max] <= vetor[indice])
            {
                break;
            }

            int temp = vetor[indice];
            vetor[indice] = vetor[indice_max];
            vetor[indice_max] = temp;

            indice = indice_max;
        }
    }

public:
    int* vetor;
    int max;
    int tam;

    HeapMax(int max)
    {
        this->max = max;
        this->tam = 0;
        this->vetor = new int[max];
    }

    void inserir(int valor)
    {
        if (tam >= max)
        {
            return;
        }

        vetor[tam] = valor;
        tam++;

        reorder_up();
    }

    int remover()
    {
        int temp = vetor[0];
        vetor[0] = vetor[tam - 1];
        vetor[tam - 1] = temp;
        tam--;

        reorder_down();

        return vetor[tam + 1];
    }
};

int main()
{
    HeapMax *heap = new HeapMax(10);

    heap->inserir(5);
    heap->inserir(2);
    heap->inserir(8);
    heap->inserir(4);
    heap->inserir(7);
    
    for (int i = 0; i < heap->tam; i++)
    {
        printf("%d\n", heap->vetor[i]);
    }

    while(heap->tam > 0){
        printf("Removeu: %d\n", heap->remover());
    }

    for (int i = 0; i < 5; i++)
    {
        printf("%d\n", heap->vetor[i]);
    }

    return 0;
}