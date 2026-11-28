#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct Data {
    int dia;
    int mes;
    int ano;
} Data;

typedef struct Veiculos {
    int id;
    char marca[30];
    char modelo[40];
    int ano;
    char categoria[40];
    char combustivel[30];
    int cilindros;
    double cilindrada;
    char transmissao[22];
    char tracao[35];
    double consumo_cidade;
    double consumo_estrada;
    double co2;
    bool turbo;
    Data data_registro;
} Veiculos;


// ==================== PROTOTIPOS ====================

Veiculos* LerCSV(char* caminhoArquivo, int* n);
Veiculos* ParseVeiculo(char* s);
Data ParseData(char* s);

void formatVeiculo(Veiculos v, char* buffer);
void formatData(Data d, char* buffer);
void formatCombustivel(const char* combustivel, char* buffer);

int* LerIds(int* qtdIds);
Veiculos* buscarPorId(Veiculos* veiculos, int n, int id);

typedef struct No {
    Veiculos elemento;
    struct No* esq;
    struct No* dir;
} No;

No* inserir(No* raiz, Veiculos elemento);
bool pesquisar(No* raiz, char* modelo);
void caminharCentral(No* raiz);
void liberarArvore(No* raiz);


// ==================== LER CSV ====================

Veiculos* LerCSV(char* caminhoArquivo, int* n) {

    FILE* arquivo = fopen(caminhoArquivo, "r");

    if (arquivo == NULL) {
        return NULL;
    }

    int capacidade = 100;

    Veiculos* veiculos = malloc(capacidade * sizeof(Veiculos));

    char linha[500];
    *n = 0;

    // Ignora o cabecalho
    fgets(linha, sizeof(linha), arquivo);

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {

        strtok(linha, "\n");

        Veiculos* v = ParseVeiculo(linha);

        veiculos[*n] = *v;

        free(v);

        (*n)++;

        // Aumenta o vetor se necessario
        if (*n >= capacidade) {
            capacidade *= 2;
            veiculos = realloc(veiculos, capacidade * sizeof(Veiculos));
        }
    }

    fclose(arquivo);

    return veiculos;
}


// ==================== PARSE VEICULO ====================

Veiculos* ParseVeiculo(char* s) {

    Veiculos* v = malloc(sizeof(Veiculos));

    char turbo[6];
    char data[11];

    sscanf(s,
        "%d,%29[^,],%39[^,],%d,%39[^,],%29[^,],%d,%lf,%21[^,],%34[^,],%lf,%lf,%lf,%5[^,],%10[^\n]",
        &v->id,
        v->marca,
        v->modelo,
        &v->ano,
        v->categoria,
        v->combustivel,
        &v->cilindros,
        &v->cilindrada,
        v->transmissao,
        v->tracao,
        &v->consumo_cidade,
        &v->consumo_estrada,
        &v->co2,
        turbo,
        data
    );

    v->turbo = strcmp(turbo, "true") == 0;
    v->data_registro = ParseData(data);

    return v;
}


// ==================== PARSE DATA ====================

Data ParseData(char* s) {

    Data data;

    sscanf(s, "%d-%d-%d",
        &data.ano,
        &data.mes,
        &data.dia
    );

    return data;
}


// ==================== FORMAT DATA ====================

void formatData(Data d, char* buffer) {

    sprintf(buffer, "%02d/%02d/%04d",
        d.dia,
        d.mes,
        d.ano
    );
}


// ==================== FORMAT COMBUSTIVEL ====================

void formatCombustivel(const char* combustivel, char* buffer) {

    char temp[30];

    sprintf(temp, "%s", combustivel);

    for (int i = 0; temp[i] != '\0'; i++) {

        if (temp[i] == ';') {
            temp[i] = ',';
        }
    }

    sprintf(buffer, "[%s]", temp);
}


// ==================== FORMAT VEICULO ====================

void formatVeiculo(Veiculos v, char* buffer) {

    char data[30];
    char combustivelFormatado[35];

    formatData(v.data_registro, data);
    formatCombustivel(v.combustivel, combustivelFormatado);

    sprintf(buffer,
        "[%d ## %s ## %s ## %d ## %s ## %s ## %d ## %.1lf ## %s ## %s ## %.2lf ## %.2lf ## %.1lf ## %s ## %s]",
        v.id,
        v.marca,
        v.modelo,
        v.ano,
        v.categoria,
        combustivelFormatado,
        v.cilindros,
        v.cilindrada,
        v.transmissao,
        v.tracao,
        v.consumo_cidade,
        v.consumo_estrada,
        v.co2,
        v.turbo ? "true" : "false",
        data
    );
}


// ==================== LER IDS ====================

int* LerIds(int* qtdIds) {

    int capacidade = 100;

    int* ids = malloc(capacidade * sizeof(int));

    *qtdIds = 0;

    int id;

    while (scanf("%d", &id) == 1 && id != -1) {

        ids[*qtdIds] = id;

        (*qtdIds)++;

        if (*qtdIds >= capacidade) {
            capacidade *= 2;
            ids = realloc(ids, capacidade * sizeof(int));
        }
    }

    return ids;
}


// ==================== BUSCAR VEICULO POR ID ====================

Veiculos* buscarPorId(Veiculos* veiculos, int n, int id) {

    for (int i = 0; i < n; i++) {

        if (veiculos[i].id == id) {
            return &veiculos[i];
        }
    }

    return NULL;
}


// ==================== INSERCAO NA ARVORE ====================

No* inserir(No* raiz, Veiculos elemento) {

    if (raiz == NULL) {

        No* novo = malloc(sizeof(No));

        novo->elemento = elemento;
        novo->esq = NULL;
        novo->dir = NULL;

        return novo;
    }

    if (strcmp(elemento.modelo, raiz->elemento.modelo) < 0) {

        raiz->esq = inserir(raiz->esq, elemento);

    } else if (strcmp(elemento.modelo, raiz->elemento.modelo) > 0) {

        raiz->dir = inserir(raiz->dir, elemento);
    }

    return raiz;
}


// ==================== PESQUISA NA ARVORE ====================

bool pesquisar(No* raiz, char* modelo) {

    if (raiz == NULL) {
        return false;
    }

    if (strcmp(modelo, raiz->elemento.modelo) == 0) {
        return true;
    }

    if (strcmp(modelo, raiz->elemento.modelo) < 0) {

        printf("esq ");

        return pesquisar(raiz->esq, modelo);

    } else {

        printf("dir ");

        return pesquisar(raiz->dir, modelo);
    }
}


// ==================== CAMINHAMENTO CENTRAL ====================

void caminharCentral(No* raiz) {

    if (raiz != NULL) {

        caminharCentral(raiz->esq);

        char buffer[500];

        formatVeiculo(raiz->elemento, buffer);

        printf("%s\n", buffer);

        caminharCentral(raiz->dir);
    }
}


// ==================== LIBERAR ARVORE ====================

void liberarArvore(No* raiz) {

    if (raiz != NULL) {

        liberarArvore(raiz->esq);
        liberarArvore(raiz->dir);

        free(raiz);
    }
}


// ==================== MAIN ====================

int main() {

    int n;

    // Le todos os veiculos do CSV
    Veiculos* veiculos = LerCSV("/tmp/veiculos.csv", &n);

    if (veiculos == NULL) {
        return 1;
    }

    // Le os IDs digitados
    int qtdIds;

    int* ids = LerIds(&qtdIds);

    // Cria a arvore
    No* raiz = NULL;

    // Insere os veiculos na ordem dos IDs digitados
    for (int i = 0; i < qtdIds; i++) {

        Veiculos* v = buscarPorId(veiculos, n, ids[i]);

        if (v != NULL) {
            raiz = inserir(raiz, *v);
        }
    }

    // Le os modelos para pesquisa
    char modelo[100];

    getchar();

    while (fgets(modelo, sizeof(modelo), stdin) != NULL) {

        modelo[strcspn(modelo, "\n")] = '\0';

        if (strcmp(modelo, "FIM") == 0) {
            break;
        }

        printf("raiz ");

        bool encontrado = pesquisar(raiz, modelo);

        if (encontrado) {
            printf("SIM\n");
        } else {
            printf("NAO\n");
        }
    }

    // Imprime a arvore em ordem
    caminharCentral(raiz);

    // Libera a memoria
    free(veiculos);
    free(ids);
    liberarArvore(raiz);

}