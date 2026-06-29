#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#include "benchmark.h"
#include "lista.h"
#include "avl.h"
#include "hash.h"
#include <string.h>
#include "trie.h"
#include "cuckoo.h"

#define QTD_BUSCAS 10000
#define QTD_REMOCOES 10000
#define QTD_EXECUCOES 3

double tempoAtual()
{
    LARGE_INTEGER frequencia;
    LARGE_INTEGER contador;

    QueryPerformanceFrequency(&frequencia);
    QueryPerformanceCounter(&contador);

    return (double) contador.QuadPart / frequencia.QuadPart;
}

void gerarIdsBusca(int ids[], int quantidade, int tamanho)
{
    int i;

    for(i = 0; i < quantidade; i++)
    {
        ids[i] = 1 + rand() % tamanho;
    }
}

void benchmarkClassico(Sensor sensores[], int tamanho)
{
    int execucao;
    int i;
    int id;

    int *idsBusca;

    double somaInsercaoLista = 0;
    double somaInsercaoAVL = 0;
    double somaInsercaoHash = 0;

    double somaBuscaLista = 0;
    double somaBuscaAVL = 0;
    double somaBuscaHash = 0;
    double somaInsercaoCuckoo = 0;
	double somaBuscaCuckoo = 0;
	double somaRemocaoCuckoo = 0;

    double somaRemocaoLista = 0;
    double somaRemocaoAVL = 0;
    double somaRemocaoHash = 0;

    idsBusca = (int*) malloc(QTD_BUSCAS * sizeof(int));

    if(idsBusca == NULL)
    {
        printf("Erro ao alocar memoria para IDs de busca.\n");
        return;
    }

    gerarIdsBusca(idsBusca, QTD_BUSCAS, tamanho);

    for(execucao = 0; execucao < QTD_EXECUCOES; execucao++)
    {
        Lista lista;
        NoAVL *raiz = NULL;
        HashTable hash;
        CuckooHash *cuckoo;

		cuckoo = (CuckooHash*) malloc(sizeof(CuckooHash));

		if(cuckoo == NULL)
			{
   				printf("Erro ao alocar memoria para Cuckoo Hash.\n");
    			return;
			}

        double inicio, fim;

        double tempoInsercaoLista;
        double tempoInsercaoAVL;
        double tempoInsercaoHash;

        double tempoBuscaLista;
        double tempoBuscaAVL;
        double tempoBuscaHash;

        double tempoRemocaoLista;
        double tempoRemocaoAVL;
        double tempoRemocaoHash;

        /* INSERCAO LISTA */
        inicio = tempoAtual();
        carregarLista(&lista, sensores, tamanho);
        fim = tempoAtual();
        tempoInsercaoLista = fim - inicio;

        /* INSERCAO AVL */
        inicio = tempoAtual();
        raiz = carregarAVL(sensores, tamanho);
        fim = tempoAtual();
        tempoInsercaoAVL = fim - inicio;

        /* INSERCAO HASH */
        inicio = tempoAtual();
        carregarHash(&hash, sensores, tamanho);
        fim = tempoAtual();
        inicio = tempoAtual();

		carregarCuckoo(cuckoo, sensores, tamanho);

		fim = tempoAtual();

double tempoInsercaoCuckoo = fim - inicio;
        tempoInsercaoHash = fim - inicio;

        /* BUSCA LISTA */
        inicio = tempoAtual();
        for(i = 0; i < QTD_BUSCAS; i++)
        {
            buscarLista(&lista, idsBusca[i]);
        }
        fim = tempoAtual();
        tempoBuscaLista = fim - inicio;

        /* BUSCA AVL */
        inicio = tempoAtual();
        for(i = 0; i < QTD_BUSCAS; i++)
        {
            buscarAVL(raiz, idsBusca[i]);
        }
        fim = tempoAtual();
        tempoBuscaAVL = fim - inicio;

        /* BUSCA HASH */
        inicio = tempoAtual();
        for(i = 0; i < QTD_BUSCAS; i++)
        {
            buscarHash(&hash, idsBusca[i]);
        }
        fim = tempoAtual();
        inicio = tempoAtual();

		for(i=0;i<QTD_BUSCAS;i++)
			{
    			buscarCuckoo(cuckoo, idsBusca[i]);
			}

		fim = tempoAtual();

		double tempoBuscaCuckoo = fim - inicio;
        tempoBuscaHash = fim - inicio;

        /* REMOCAO LISTA */
        inicio = tempoAtual();
        for(i = 0; i < QTD_REMOCOES; i++)
        {
            id = i + 1;
            removerLista(&lista, id);
        }
        fim = tempoAtual();
        tempoRemocaoLista = fim - inicio;

        /* REMOCAO AVL */
        inicio = tempoAtual();
        for(i = 0; i < QTD_REMOCOES; i++)
        {
            id = i + 1;
            raiz = removerAVL(raiz, id);
        }
        fim = tempoAtual();
        tempoRemocaoAVL = fim - inicio;

        /* REMOCAO HASH */
        inicio = tempoAtual();
        for(i = 0; i < QTD_REMOCOES; i++)
        {
            id = i + 1;
            removerHash(&hash, id);
        }
        fim = tempoAtual();
        inicio = tempoAtual();

		for(i=0;i<QTD_REMOCOES;i++)
			{
    			removerCuckoo(cuckoo,i+1);
			}

		fim = tempoAtual();

		double tempoRemocaoCuckoo = fim - inicio;
        tempoRemocaoHash = fim - inicio;

        somaInsercaoLista += tempoInsercaoLista;
        somaInsercaoAVL += tempoInsercaoAVL;
        somaInsercaoHash += tempoInsercaoHash;
        somaInsercaoCuckoo += tempoInsercaoCuckoo;

        somaBuscaLista += tempoBuscaLista;
        somaBuscaAVL += tempoBuscaAVL;
        somaBuscaHash += tempoBuscaHash;
        somaBuscaCuckoo += tempoBuscaCuckoo;
        

        somaRemocaoLista += tempoRemocaoLista;
        somaRemocaoAVL += tempoRemocaoAVL;
        somaRemocaoHash += tempoRemocaoHash;
        somaRemocaoCuckoo += tempoRemocaoCuckoo;

        liberarLista(&lista);
        liberarAVL(raiz);
        liberarHash(&hash);
        free(cuckoo);
    }

    double mediaInsercaoLista = somaInsercaoLista / QTD_EXECUCOES;
    double mediaInsercaoAVL = somaInsercaoAVL / QTD_EXECUCOES;
    double mediaInsercaoHash = somaInsercaoHash / QTD_EXECUCOES;
    

    double mediaBuscaLista = somaBuscaLista / QTD_EXECUCOES;
    double mediaBuscaAVL = somaBuscaAVL / QTD_EXECUCOES;
    double mediaBuscaHash = somaBuscaHash / QTD_EXECUCOES;

    double mediaRemocaoLista = somaRemocaoLista / QTD_EXECUCOES;
    double mediaRemocaoAVL = somaRemocaoAVL / QTD_EXECUCOES;
    double mediaRemocaoHash = somaRemocaoHash / QTD_EXECUCOES;
    double mediaInsercaoCuckoo = somaInsercaoCuckoo / QTD_EXECUCOES;
	double mediaBuscaCuckoo = somaBuscaCuckoo / QTD_EXECUCOES;
	double mediaRemocaoCuckoo = somaRemocaoCuckoo / QTD_EXECUCOES;

    printf("\n============================================================\n");
    printf("            RESULTADO DO BENCHMARK\n");
    printf("============================================================\n");

    printf("Dataset....................: %d sensores\n", tamanho);
    printf("Buscas por execucao........: %d\n", QTD_BUSCAS);
    printf("Remocoes por execucao......: %d\n", QTD_REMOCOES);
    printf("Quantidade de execucoes....: %d\n", QTD_EXECUCOES);
    printf("Tamanho da Hash Table......: %d posicoes\n", TAMANHO_HASH);

    printf("\n------------------------------------------------------------\n");
    printf("%-15s %-15s %-15s %-15s\n",
           "Estrutura", "Insercao(s)", "Busca(s)", "Remocao(s)");
    printf("------------------------------------------------------------\n");

    printf("%-15s %-15.8f %-15.8f %-15.8f\n",
           "Lista", mediaInsercaoLista, mediaBuscaLista, mediaRemocaoLista);

    printf("%-15s %-15.8f %-15.8f %-15.8f\n",
           "AVL", mediaInsercaoAVL, mediaBuscaAVL, mediaRemocaoAVL);

    printf("%-15s %-15.8f %-15.8f %-15.8f\n",
           "Hash", mediaInsercaoHash, mediaBuscaHash, mediaRemocaoHash);
           printf("%-15s %-15.8f %-15.8f %-15.8f\n",
       "Cuckoo",
       mediaInsercaoCuckoo,
       mediaBuscaCuckoo,
       mediaRemocaoCuckoo);

    printf("------------------------------------------------------------\n");

    printf("\nMELHORES RESULTADOS\n");

    printf("Melhor insercao: ");
    if(mediaInsercaoLista <= mediaInsercaoAVL && mediaInsercaoLista <= mediaInsercaoHash)
        printf("Lista Encadeada\n");
    else if(mediaInsercaoAVL <= mediaInsercaoLista && mediaInsercaoAVL <= mediaInsercaoHash)
        printf("AVL\n");
    else
        printf("Hash Table\n");

    printf("Melhor busca...: ");
    if(mediaBuscaLista <= mediaBuscaAVL && mediaBuscaLista <= mediaBuscaHash)
        printf("Lista Encadeada\n");
    else if(mediaBuscaAVL <= mediaBuscaLista && mediaBuscaAVL <= mediaBuscaHash)
        printf("AVL\n");
    else
        printf("Hash Table\n");

    printf("Melhor remocao.: ");
    if(mediaRemocaoLista <= mediaRemocaoAVL && mediaRemocaoLista <= mediaRemocaoHash)
        printf("Lista Encadeada\n");
    else if(mediaRemocaoAVL <= mediaRemocaoLista && mediaRemocaoAVL <= mediaRemocaoHash)
        printf("AVL\n");
    else
        printf("Hash Table\n");

    printf("\nANALISE AUTOMATICA\n");

    printf("O benchmark foi executado %d vezes e os valores exibidos representam a media.\n", QTD_EXECUCOES);
    printf("Os IDs de busca foram gerados antes da medicao, evitando incluir o custo do rand() nos tempos.\n\n");

    printf("A Lista Encadeada tende a apresentar maior tempo em busca e remocao,\n");
    printf("pois percorre os elementos sequencialmente, caracterizando comportamento O(n).\n\n");

    printf("A AVL tende a manter bom desempenho em busca, insercao e remocao,\n");
    printf("pois permanece balanceada e trabalha com complexidade O(log n).\n\n");

    printf("A Hash Table pode apresentar excelente desempenho medio O(1),\n");
    printf("mas seu resultado depende diretamente do tamanho da tabela e da taxa de colisoes.\n");

    printf("============================================================\n");

    free(idsBusca);
}
Sensor* buscarNomeLista(Sensor sensores[], int tamanho, char nome[])
{
    int i;

    for(i = 0; i < tamanho; i++)
    {
        if(strcmp(sensores[i].nome, nome) == 0)
        {
            return &sensores[i];
        }
    }

    return NULL;
}

void benchmarkTrie(Sensor sensores[], int tamanho)
{
    NoTrie *raiz;
    int i;
    int id;
    char nomesBusca[10000][30];

    double inicio, fim;
    double tempoLista;
    double tempoTrie;

    raiz = carregarTrie(sensores, tamanho);

    for(i = 0; i < 10000; i++)
    {
        id = 1 + rand() % tamanho;
        sprintf(nomesBusca[i], "Sensor_%05d", id);
    }

    inicio = tempoAtual();

    for(i = 0; i < 10000; i++)
    {
        buscarNomeLista(sensores, tamanho, nomesBusca[i]);
    }

    fim = tempoAtual();
    tempoLista = fim - inicio;

    inicio = tempoAtual();

    for(i = 0; i < 10000; i++)
    {
        buscarTrie(raiz, nomesBusca[i]);
    }

    fim = tempoAtual();
    tempoTrie = fim - inicio;

    printf("\n============================================================\n");
    printf("              BENCHMARK DA TRIE\n");
    printf("============================================================\n");

    printf("Dataset....................: %d sensores\n", tamanho);
    printf("Buscas por nome............: 10000\n");

    printf("\n------------------------------------------------------------\n");
    printf("%-20s %-15s\n", "Estrutura", "Busca(s)");
    printf("------------------------------------------------------------\n");
    printf("%-20s %-15.8f\n", "Lista por nome", tempoLista);
    printf("%-20s %-15.8f\n", "Trie", tempoTrie);
    printf("------------------------------------------------------------\n");

    printf("\nANALISE AUTOMATICA\n");
    printf("A Trie apresentou vantagem em buscas por strings,\n");
    printf("pois percorre diretamente os caracteres do nome do sensor.\n");
    printf("Ja a busca por nome em vetor/lista exige comparacao sequencial.\n");

    printf("============================================================\n");

    liberarTrie(raiz);
}