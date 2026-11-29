#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define TAM_TAB 83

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

// Tabela hash direta com rehash
typedef struct TabelaHash {
    Veiculos elementos[TAM_TAB];
    bool ocupado[TAM_TAB];
} TabelaHash;

void inicializarTabela(TabelaHash* t);
int hash1(char* modelo);
int hash2(char* modelo);
void inserir(TabelaHash* t, Veiculos elemento);
int pesquisar(TabelaHash* t, char* modelo);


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


// ==================== TABELA HASH COM REHASH ====================

void inicializarTabela(TabelaHash* t) {

    for (int i = 0; i < TAM_TAB; i++) {
        t->ocupado[i] = false;
    }
}

// Soma dos codigos ASCII do modelo
static int somaAscii(char* modelo) {

    int soma = 0;

    for (int i = 0; modelo[i] != '\0'; i++) {
        soma += (unsigned char) modelo[i];
    }

    return soma;
}

// Primeira funcao: (ASCII modelo) mod tamTab
int hash1(char* modelo) {
    return somaAscii(modelo) % TAM_TAB;
}

// Segunda funcao (rehash): (ASCII modelo + 1) mod tamTab
int hash2(char* modelo) {
    return (somaAscii(modelo) + 1) % TAM_TAB;
}

// INSERCAO
void inserir(TabelaHash* t, Veiculos elemento) {

    int pos = hash1(elemento.modelo);

    if (!t->ocupado[pos]) {

        t->elementos[pos] = elemento;
        t->ocupado[pos] = true;

    } else {

        // colisao: tenta a segunda funcao
        pos = hash2(elemento.modelo);

        if (!t->ocupado[pos]) {

            t->elementos[pos] = elemento;
            t->ocupado[pos] = true;

        } else {
            // colisao nas duas funcoes: nao insere, imprime o modelo
            printf("%s\n", elemento.modelo);
        }
    }
}

// PESQUISA: retorna a posicao (0 a 82) ou -1 se nao encontrar
int pesquisar(TabelaHash* t, char* modelo) {

    int pos = hash1(modelo);

    if (t->ocupado[pos] && strcmp(t->elementos[pos].modelo, modelo) == 0) {
        return pos;
    }

    pos = hash2(modelo);

    if (t->ocupado[pos] && strcmp(t->elementos[pos].modelo, modelo) == 0) {
        return pos;
    }

    return -1;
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

    // Cria a tabela (grande, entao fica no heap)
    TabelaHash* tabela = malloc(sizeof(TabelaHash));
    inicializarTabela(tabela);

    // Insere os veiculos na ordem dos IDs digitados
    for (int i = 0; i < qtdIds; i++) {

        Veiculos* v = buscarPorId(veiculos, n, ids[i]);

        if (v != NULL) {
            inserir(tabela, *v);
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

        int pos = pesquisar(tabela, modelo);

        if (pos == -1) {
            printf("-1\n");
        } else {
            char buffer[500];
            formatVeiculo(tabela->elementos[pos], buffer);
            printf("%d %s\n", pos, buffer);
        }
    }

    // Libera a memoria
    free(veiculos);
    free(ids);
    free(tabela);

}