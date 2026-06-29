#include <stdio.h>
#include <stdlib.h>
#include "menu.h"
#include "dataset.h"
#include "lista.h"
#include "avl.h"
#include "hash.h"
#include "benchmark.h"
#include "trie.h"
#include "cuckoo.h"
void menuLista(Sensor sensores[], int tamanho)
{
    Lista lista;
    inicializarLista(&lista);

    int i;
    for(i = 0; i < tamanho; i++)
    {
        inserirLista(&lista, sensores[i]);
    }

    int opcao;
    int id;
    Sensor *encontrado;

    do
    {
        printf("\n========== LISTA ENCADEADA ==========\n");
        printf("1 - Buscar sensor por ID\n");
        printf("2 - Remover sensor por ID\n");
        printf("3 - Mostrar quantidade\n");
        printf("0 - Voltar\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch(opcao)
        {
            case 1:
                printf("Digite o ID: ");
                scanf("%d", &id);

                encontrado = buscarLista(&lista, id);

                if(encontrado != NULL)
                {
                    imprimirSensor(*encontrado);
                    printf("Classificacao: %s\n", classificarSensor(*encontrado));
                }
                else
                {
                    printf("Sensor nao encontrado.\n");
                }
                break;

            case 2:
                printf("Digite o ID para remover: ");
                scanf("%d", &id);

                if(removerLista(&lista, id))
                    printf("Sensor removido com sucesso.\n");
                else
                    printf("Sensor nao encontrado.\n");
                break;

            case 3:
                imprimirResumoLista(&lista);
                break;

            case 0:
                printf("Voltando ao menu principal...\n");
                break;

            default:
                printf("Opcao invalida.\n");
        }

    } while(opcao != 0);

    liberarLista(&lista);
}
void menuAVL(Sensor sensores[], int tamanho)
{
    NoAVL *raiz = NULL;

    int i;
    for(i = 0; i < tamanho; i++)
    {
        raiz = inserirAVL(raiz, sensores[i]);
    }

    int opcao;
    int id;
    Sensor *encontrado;

    do
    {
        printf("\n========== ARVORE AVL ==========\n");
        printf("Altura da arvore: %d\n", altura(raiz));
        printf("1 - Buscar sensor por ID\n");
        printf("0 - Voltar\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch(opcao)
        {
            case 1:
                printf("Digite o ID: ");
                scanf("%d", &id);

                encontrado = buscarAVL(raiz, id);

                if(encontrado != NULL)
                {
                    imprimirSensor(*encontrado);
                    printf("Classificacao: %s\n", classificarSensor(*encontrado));
                }
                else
                {
                    printf("Sensor nao encontrado.\n");
                }
                break;

            case 0:
                printf("Voltando ao menu principal...\n");
                break;

            default:
                printf("Opcao invalida.\n");
        }

    } while(opcao != 0);

    liberarAVL(raiz);
}
void menuHash(Sensor sensores[], int tamanho)
{
    HashTable hash;

    inicializarHash(&hash);

    int i;

    for(i=0;i<tamanho;i++)
    {
        inserirHash(&hash,sensores[i]);
    }

    int opcao;
    int id;

    Sensor *encontrado;

    do
    {
        printf("\n========== HASH TABLE ==========\n");

        printf("1 - Buscar Sensor\n");
        printf("2 - Remover Sensor\n");
        printf("0 - Voltar\n");

        printf("\nOpcao: ");
        scanf("%d",&opcao);

        switch(opcao)
        {

        case 1:

            printf("Digite o ID: ");
            scanf("%d",&id);

            encontrado = buscarHash(&hash,id);

            if(encontrado!=NULL)
            {
                imprimirSensor(*encontrado);

                printf("Classificacao: %s\n",
                       classificarSensor(*encontrado));
            }
            else
            {
                printf("Sensor nao encontrado.\n");
            }

            break;

        case 2:

            printf("Digite o ID: ");
            scanf("%d",&id);

            if(removerHash(&hash,id))
                printf("Sensor removido.\n");
            else
                printf("Sensor nao encontrado.\n");

            break;

        }

    }while(opcao!=0);

    liberarHash(&hash);

}
void menuTrie(Sensor sensores[], int tamanho)
{
    NoTrie *raiz = carregarTrie(sensores, tamanho);

    int opcao;
    char nome[30];
    Sensor *encontrado;

    do
    {
        printf("\n========== TRIE ==========\n");
        printf("Busca por nome do sensor\n");
        printf("Exemplo: Sensor_00001\n");
        printf("1 - Buscar sensor por nome\n");
        printf("0 - Voltar\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch(opcao)
        {
            case 1:
                printf("Digite o nome do sensor: ");
                scanf("%s", nome);

                encontrado = buscarTrie(raiz, nome);

                if(encontrado != NULL)
                {
                    imprimirSensor(*encontrado);
                    printf("Classificacao: %s\n", classificarSensor(*encontrado));
                }
                else
                {
                    printf("Sensor nao encontrado.\n");
                }
                break;

            case 0:
                printf("Voltando ao menu principal...\n");
                break;

            default:
                printf("Opcao invalida.\n");
        }

    } while(opcao != 0);

    liberarTrie(raiz);
}
void menuCuckoo(Sensor sensores[], int tamanho)
{
    CuckooHash *cuckoo;

cuckoo = (CuckooHash*) malloc(sizeof(CuckooHash));

if(cuckoo == NULL)
{
    printf("Erro ao alocar memoria para Cuckoo Hash.\n");
    return;
}

carregarCuckoo(cuckoo, sensores, tamanho);

    int opcao;
    int id;

    Sensor *encontrado;

    do
    {
        printf("\n=====================================\n");
        printf("          CUCKOO HASH\n");
        printf("=====================================\n");

        printf("1 - Buscar Sensor\n");
        printf("2 - Remover Sensor\n");
        printf("0 - Voltar\n");

        printf("\nOpcao: ");
        scanf("%d",&opcao);

        switch(opcao)
        {

        case 1:

            printf("Digite o ID: ");
            scanf("%d",&id);

            encontrado = buscarCuckoo(cuckoo,id);

            if(encontrado!=NULL)
            {
                imprimirSensor(*encontrado);

                printf("Classificacao: %s\n",
                       classificarSensor(*encontrado));
            }
            else
            {
                printf("Sensor nao encontrado.\n");
            }

            break;

        case 2:

            printf("Digite o ID: ");
            scanf("%d",&id);

            if(removerCuckoo(cuckoo,id))
                printf("Sensor removido com sucesso.\n");
            else
                printf("Sensor nao encontrado.\n");

            break;

        case 0:

            printf("Voltando...\n");

            break;

        default:

            printf("Opcao invalida.\n");

        }

    }while(opcao!=0);

}
void menuPrincipal(Sensor sensores[], int tamanho)
{
    int opcao;

    do
    {
        printf("\n====================================================\n");
printf("                      SIMI\n");
printf("   Sistema Inteligente de Monitoramento Industrial\n");
printf("====================================================\n");

printf("1 - Mostrar amostra do dataset\n");
printf("2 - Estatisticas do dataset\n");

printf("\n---------------- ESTRUTURAS CLASSICAS --------------\n");
printf("3 - Lista Encadeada\n");
printf("4 - Arvore AVL\n");
printf("5 - Hash Table\n");

printf("\n-------------------- ANALISE ------------------------\n");
printf("6 - Benchmark estruturas classicas\n");

printf("\n--------------- ESTRUTURAS AVANCADAS ---------------\n");
printf("7 - Trie\n");
printf("8 - Cuckoo Hash\n");
printf("9 - Benchmark Trie\n");

printf("\n0 - Sair\n");
printf("====================================================\n");
printf("Opcao: ");
scanf ("%d", &opcao);

        switch(opcao)
        {
            case 1:
                imprimirAmostraDataset(sensores, 5);
                break;

            case 2:
                printf("\nMedia de temperatura: %.2f C\n",
                       calcularMediaTemperatura(sensores, tamanho));

                printf("Sensores criticos: %d\n",
                       contarSensoresCriticos(sensores, tamanho));
                break;

            case 3:
                menuLista(sensores, tamanho);
                break;
            case 4:
   				 menuAVL(sensores, tamanho);
    			break;
    		case 5:
    			menuHash(sensores, tamanho);
   				 break;
			case 6:
    			benchmarkClassico(sensores, tamanho);
   				 break;
   			case 7:
   				 menuTrie(sensores, tamanho);
   				 break;
   			case 8:
    			menuCuckoo(sensores,tamanho);
   				break;
   			case 9:
    			benchmarkTrie(sensores, tamanho);
    			break;
            case 0:
                printf("Encerrando sistema...\n");
                break;

            default:
                printf("Opcao invalida.\n");
        }

    } while(opcao != 0);
}