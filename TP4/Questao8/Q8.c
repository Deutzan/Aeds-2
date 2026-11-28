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
    bool cor;              // true = vermelho, false = preto
    struct No* esq;
    struct No* dir;
} No;

void inserir(No** raiz, Veiculos elemento);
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


// ==================== ARVORE RUBRO-NEGRA ====================

static No* criarNo(Veiculos elemento, bool cor) {
    No* novo = malloc(sizeof(No));
    novo->elemento = elemento;
    novo->cor = cor;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

// ---------- ROTACOES ----------

static No* rotacionarDir(No* no) {
    No* noEsq = no->esq;
    No* noEsqDir = noEsq->dir;

    noEsq->dir = no;
    no->esq = noEsqDir;

    return noEsq;
}

static No* rotacionarEsq(No* no) {
    No* noDir = no->dir;
    No* noDirEsq = noDir->esq;

    noDir->esq = no;
    no->dir = noDirEsq;

    return noDir;
}

static No* rotacionarDirEsq(No* no) {
    no->dir = rotacionarDir(no->dir);
    return rotacionarEsq(no);
}

static No* rotacionarEsqDir(No* no) {
    no->esq = rotacionarEsq(no->esq);
    return rotacionarDir(no);
}

// ---------- BALANCEAMENTO ----------

// Se o pai e vermelho, rotaciona o avo e reestabelece as cores
static void balancear(No** raiz, No* bisavo, No* avo, No* pai, No* i) {

    if (pai->cor == true) {

        No* novoAvo;

        if (strcmp(pai->elemento.modelo, avo->elemento.modelo) > 0) {
            // rotacao a esquerda ou direita-esquerda
            if (strcmp(i->elemento.modelo, pai->elemento.modelo) > 0) {
                novoAvo = rotacionarEsq(avo);
            } else {
                novoAvo = rotacionarDirEsq(avo);
            }
        } else {
            // rotacao a direita ou esquerda-direita
            if (strcmp(i->elemento.modelo, pai->elemento.modelo) < 0) {
                novoAvo = rotacionarDir(avo);
            } else {
                novoAvo = rotacionarEsqDir(avo);
            }
        }

        // Reconecta a subarvore rotacionada ao bisavo
        if (bisavo == NULL) {
            *raiz = novoAvo;
        } else if (strcmp(novoAvo->elemento.modelo, bisavo->elemento.modelo) < 0) {
            bisavo->esq = novoAvo;
        } else {
            bisavo->dir = novoAvo;
        }

        // Cores apos a rotacao
        novoAvo->cor = false;
        novoAvo->esq->cor = true;
        novoAvo->dir->cor = true;
    }
}

// ---------- INSERCAO RECURSIVA (top-down) ----------

static void inserirRec(No** raiz, Veiculos elemento,
                       No* bisavo, No* avo, No* pai, No* i) {

    if (i == NULL) {

        if (strcmp(elemento.modelo, pai->elemento.modelo) < 0) {
            i = pai->esq = criarNo(elemento, true);
        } else {
            i = pai->dir = criarNo(elemento, true);
        }

        if (pai->cor == true) {
            balancear(raiz, bisavo, avo, pai, i);
        }

    } else {

        // Achou um 4-no: faz o split e depois balanceia
        if (i->esq != NULL && i->dir != NULL &&
            i->esq->cor == true && i->dir->cor == true) {

            i->cor = true;
            i->esq->cor = false;
            i->dir->cor = false;

            if (i == *raiz) {
                i->cor = false;
            } else if (pai->cor == true) {
                balancear(raiz, bisavo, avo, pai, i);
            }
        }

        int cmp = strcmp(elemento.modelo, i->elemento.modelo);

        if (cmp < 0) {
            inserirRec(raiz, elemento, avo, pai, i, i->esq);
        } else if (cmp > 0) {
            inserirRec(raiz, elemento, avo, pai, i, i->dir);
        }
        // cmp == 0: modelo repetido, ignora
    }
}

void inserir(No** raiz, Veiculos elemento) {

    No* r = *raiz;

    // Arvore vazia
    if (r == NULL) {
        *raiz = criarNo(elemento, false);

    // Arvore com um elemento
    } else if (r->esq == NULL && r->dir == NULL) {

        int cmp = strcmp(elemento.modelo, r->elemento.modelo);

        if (cmp < 0) {
            r->esq = criarNo(elemento, true);
        } else if (cmp > 0) {
            r->dir = criarNo(elemento, true);
        }

    // Arvore com dois elementos (raiz e dir)
    } else if (r->esq == NULL) {

        if (strcmp(elemento.modelo, r->elemento.modelo) < 0) {
            r->esq = criarNo(elemento, false);

        } else if (strcmp(elemento.modelo, r->dir->elemento.modelo) < 0 &&
                   strcmp(elemento.modelo, r->elemento.modelo) > 0) {
            r->esq = criarNo(r->elemento, false);
            r->elemento = elemento;

        } else if (strcmp(elemento.modelo, r->dir->elemento.modelo) > 0) {
            r->esq = criarNo(r->elemento, false);
            r->elemento = r->dir->elemento;
            r->dir->elemento = elemento;

        } else {
            return; // repetido
        }

        r->esq->cor = false;
        r->dir->cor = false;

    // Arvore com dois elementos (raiz e esq)
    } else if (r->dir == NULL) {

        if (strcmp(elemento.modelo, r->elemento.modelo) > 0) {
            r->dir = criarNo(elemento, false);

        } else if (strcmp(elemento.modelo, r->esq->elemento.modelo) > 0 &&
                   strcmp(elemento.modelo, r->elemento.modelo) < 0) {
            r->dir = criarNo(r->elemento, false);
            r->elemento = elemento;

        } else if (strcmp(elemento.modelo, r->esq->elemento.modelo) < 0) {
            r->dir = criarNo(r->elemento, false);
            r->elemento = r->esq->elemento;
            r->esq->elemento = elemento;

        } else {
            return; // repetido
        }

        r->esq->cor = false;
        r->dir->cor = false;

    // Arvore com tres ou mais elementos
    } else {
        inserirRec(raiz, elemento, NULL, NULL, NULL, r);
    }

    (*raiz)->cor = false; // raiz sempre preta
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
            inserir(&raiz, *v);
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