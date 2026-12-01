#include <stdio.h>
#include <stdlib.h>


typedef struct Lista{
    struct Celula* inicio;
}Lista;

typedef struct Celula{
    int elemento;
    struct Celula* prox;

}Celula;

struct Celula* CriarCelula(int elemento){
    struct Celula* nova = malloc(sizeof(struct Celula));
    nova->elemento = elemento;
    nova->prox = NULL;
    return nova;
}

int Hash(int x, int n) {
    int r = x % n;
    return (r < 0) ? r + n : r;
}

void Inserir(struct Lista* lista, int elemento, int n){
    int pos = Hash(elemento, n);

    struct Celula* aux = CriarCelula(elemento);
    if (aux == NULL) return;

    aux->prox = lista[pos].inicio;
    lista[pos].inicio = aux;

    printf("LIVRO %d INSERIDO\n", elemento);
    
}

void Pesquisar(struct Lista* lista, int elemento, int n){
    int pos = Hash(elemento, n);
    
    for(struct Celula* aux = lista[pos].inicio; aux != NULL; aux = aux->prox){
        if(aux->elemento == elemento){
            printf("LIVRO %d ENCONTRADO\n", elemento);
            return;
        }
    }
    printf("LIVRO %d NAO ENCONTRADO\n", elemento);
}

void Remover(struct Lista* lista, int elemento, int n){
    int pos = Hash(elemento, n);
    struct Celula* aux = lista[pos].inicio;
    struct Celula* ant = NULL;

    while(aux != NULL && aux->elemento != elemento){
        ant = aux;
        aux = aux->prox;
    }

    if(aux == NULL){
        printf("LIVRO %d NAO ENCONTRADO\n", elemento);
        return;
    }

    if(ant == NULL){
        lista[pos].inicio = aux->prox;
    } else {
        ant->prox = aux->prox;
    }

    free(aux);
    printf("LIVRO %d REMOVIDO\n", elemento);
}

void Mostrar(struct Lista* lista, int n){
    for(int i = 0; i < n; i++){
        printf("%d: ", i);
        struct Celula* aux = lista[i].inicio;
        if(aux == NULL){
            printf("\n");
        } else {
            while(aux != NULL){
                printf("%d ", aux->elemento);
                aux = aux->prox;
            }
            printf("\n");
        }
    }
}
int main(){

int n,m;//n = tamanho tabela ,m = quantidade de operações
scanf("%d %d", &n, &m);

struct Lista* lista = malloc(n * sizeof(struct Lista));

for(int i = 0; i < n; i++){
    lista[i].inicio = NULL;
}

for(int i = 0; i < m; i++){
    int elemento;
    char op;
    scanf(" %c", &op);
    scanf("%d",&elemento); // Limpa o buffer do teclado

    switch(op){
        case 'I':
            Inserir(lista, elemento, n);
            break;
        case 'P':
            Pesquisar(lista, elemento, n);
            break;
        case 'R':
            Remover(lista, elemento, n);
            break;
        default:
            printf("OPERACAO INVALIDA\n");
            break;
    }
}
printf("/n");
Mostrar(lista, n);

free(lista);
}