#include <stdio.h>
#include <stdlib.h>
#include "tempo.h"

void insertionSort(int *vet, int tam) {
  tempo();
  int i, valor, j;
  for (i = 1; i < tam; i++) {
    valor = vet[i];
    j = i - 1;
    while (j >= 0 && vet[j] > valor) {
      vet[j + 1] = vet[j];
      j--;
    }
    vet[j + 1] = valor;
  }
  printf("\nTempo gasto no ordenamento: %lu ms\n", tempo());
}

int main() {
  int *vet;
  int tam = 0, i;
  int val;

  printf("Quantos elementos?\n");
  scanf("%d", &tam);

  if (tam <= 0) {
    printf("ERRO tam tem que ser positivo\n");
    return (1);
  }

  vet = (int *)malloc(tam * sizeof(int));

  if (vet == NULL) {
    printf("ERRO na alocação de %d elementos\n", tam);
    return (2);
  }

  for (i = 0; i < tam; i++) {
    vet[i] = (tam - i) * 2;
  }
  
  printf("Qual valor deseja buscar?\n");
  scanf("%d", &val);

  printf("\n ================Versão A================n");

  tempo();

  for (i = 0; i < tam; i++) {
    if(vet[i] == val) {
        printf("\nO valor %d está na posicão %d\n", val, i);
        break;
    }
    else if (i == tam - 1 && vet[i] !=  val) {
        printf("\nO valor %d não está no vetor\n", val);
    }
  }

  printf("\nTempo gasto na primeira busca: %lu ms\n", tempo());

  printf("\n ================Versão B================n");

  insertionSort(vet, tam);

  tempo();

  for (i = 0; i < tam; i++) {
    if(vet[i] == val) {
        printf("\nO valor %d está na posicão %d\n", val, i);
        break;
    }
    else if (vet[i] > val) {
        printf("\nO valor %d não está no vetor\n", val);
        break;
    }
  }

  printf("\nTempo gasto na segunda busca: %lu ms\n", tempo());

  return (0);
}
/* 
NOTAS:
  Nomes: Augusto Rosa, Gabriel Flores, Eduarda Santos, Melissa Gheller e Rafaella Gonçalves;
  Testes:
    100 elementos:
      sem ordenamento:
        com valor encontrado: 9ms (100 foi o valor buscado)
        sem valor encontrado: 10ms (199 não foi o valor buscado)
      com ordenamento:
        com valor encontrado: 5ms (100 foi o valor buscado)
        sem valor encontrado: 4ms (199 não foi o valor buscado)
        tempo do sort: 28 ms
    1000 elementos:
      sem ordenamento:
        com valor encontrado: 10ms (1480 foi o valor buscado)
        sem valor encontrado: 11ms (1001 não foi o valor buscado)
      com ordenamento:
        com valor encontrado: 7ms (1480 foi o valor buscado)
        sem valor encontrado: 5ms (1001 não foi o valor buscado)
        tempo do sort: 2048ms
    5000 elementos:
      sem ordenamento:
        com valor encontrado: 17ms (4880 foi o valor buscado)
        sem valor encontrado: 24ms (1 não foi o valor buscado)
      com ordenamento:
        com valor encontrado: 11ms (4880 foi o valor buscado)
        sem valor encontrado: 2ms (1 não foi o valor buscado)
        tempo do sort: 36344ms
    10000 elementos:
      sem ordenamento:
        com valor encontrado: 22ms (10000 foi o valor buscado)
        sem valor encontrado: 62ms (10001 não foi o valor buscado)
      com ordenamento:
        com valor encontrado: 9ms (10000 foi o valor buscado)
        sem valor encontrado: 7ms (10001 não foi o valor buscado)
        tempo do sort: 127130ms

  Observações:
  - O tempo do sort escala com o tamanho do vetor.
  - O tempo de busca em um vetor ordenado é menor do que em um vetor desordenado. 
    Ambos são uma busca linear porém o ordenado para quando o valor buscado é menor do que o elemento atual na leitura.
    Em casos onde ambos os valores são encontrados em posições ainda próximas(ex: 499 no ordenado e 500 no não ordenado) houve uma diferença de tempo mínima sempre sendo o ordenado mais rápido, o que não faz muito sentido(deve ser por causa dos IFs ou algo assim).
  - A busca no algoritmo ordenado poderia ser mais eficiente se fosse binária, ai teriamos uma vantagem maior com o sort.

  Questões:
  1) Para descobrir que não há um valor no vetor na versão A é preciso percorrer o vetor inteiro.
  2) Na versão B é possível parar a busca assim que encontramos um elemento maior que o valor buscado, mas no pior caso utilizando uma busca linear ainda é necessário percorrer todo o vetor.
  3) O tempo de execução aumenta a medida que o vetor cresce, principalmente na parte de ordenação.
*/