#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#include "personagem.h"

/* Lista e controle */
Personagem lista[MAX_PERSONAGENS];
int qtd = 0;
int metodo_ordenacao = 0;

/* ------------------ Funções utilitárias ------------------ */

void lerString(const char *prompt, char *dest, int maxlen) {
    printf("%s", prompt);
    if (fgets(dest, maxlen, stdin) != NULL) {
        size_t ln = strlen(dest);
        if (ln > 0 && dest[ln-1] == '\n') dest[ln-1] = '\0';
    }
}

int lerInteiro(const char *prompt, int minv, int maxv) {
    char buf[256];
    int v;
    while (1) {
        printf("%s", prompt);
        if (!fgets(buf, sizeof(buf), stdin)) return minv;
        if (sscanf(buf, "%d", &v) == 1 && v >= minv && v <= maxv)
            return v;

        printf("Entrada inválida. Digite entre %d e %d.\n", minv, maxv);
    }
}

TipoDado lerDado() {
    char buf[32];
    while (1) {
        printf("Tipo de dado (d4, d6, d8, d10, d12, d20): ");
        fgets(buf, sizeof(buf), stdin);
        buf[strcspn(buf, "\n")] = '\0';

        for (int i=0;i<(int)strlen(buf);i++) buf[i] = tolower(buf[i]);

        if      (!strcmp(buf,"d4"))  return D4;
        else if (!strcmp(buf,"d6"))  return D6;
        else if (!strcmp(buf,"d8"))  return D8;
        else if (!strcmp(buf,"d10")) return D10;
        else if (!strcmp(buf,"d12")) return D12;
        else if (!strcmp(buf,"d20")) return D20;

        printf("Dado inválido.\n");
    }
}

/* ------------------ CRUD ------------------ */

bool adicionarPersonagem(const char *nome, int nivel, TipoDado dado) {
    if (qtd >= MAX_PERSONAGENS) {
        printf("Lista cheia.\n");
        return false;
    }
    strncpy(lista[qtd].nome, nome, MAX_NOME);
    lista[qtd].nivel = nivel;
    lista[qtd].dado = dado;
    lista[qtd].iniciativa = 0;
    qtd++;
    return true;
}

int buscarPorNome(const char *nome) {
    for (int i=0;i<qtd;i++) {
        if (strcmp(lista[i].nome, nome) == 0)
            return i;
    }
    return -1;
}

bool removerPersonagemPorIndice(int idx) {
    if (idx < 0 || idx >= qtd) return false;
    for (int i=idx;i<qtd-1;i++)
        lista[i] = lista[i+1];
    qtd--;
    return true;
}

/* ------------------ Exibição ------------------ */

void mostrarPersonagem(const Personagem *p, int idx) {
    printf("%2d) %-20s  Nível:%2d  Dado:d%-2d  Ini:%3d\n",
           idx+1, p->nome, p->nivel, (int)p->dado, p->iniciativa);
}

void listarTodos() {
    if (qtd == 0) {
        printf("(lista vazia)\n");
        return;
    }
    for (int i=0;i<qtd;i++)
        mostrarPersonagem(&lista[i], i);
}

/* ------------------ Iniciativa ------------------ */

int rolarDado(int faces) {
    return (rand() % faces) + 1;
}

void recalcularIniciativas() {
    for (int i=0;i<qtd;i++) {
        lista[i].iniciativa = lista[i].nivel +
                              rolarDado((int)lista[i].dado);
    }
}

/* ------------------ Ordenação ------------------ */

void swapP(Personagem *a, Personagem *b) {
    Personagem tmp = *a;
    *a = *b;
    *b = tmp;
}

/* QuickSort */
int particiona(Personagem arr[], int low, int high) {
    int pivot = arr[high].iniciativa;
    int i = low - 1;
    for (int j=low;j<high;j++) {
        if (arr[j].iniciativa > pivot) {
            i++;
            swapP(&arr[i], &arr[j]);
        }
    }
    swapP(&arr[i+1], &arr[high]);
    return i+1;
}

void quickSort(Personagem arr[], int low, int high) {
    if (low < high) {
        int pi = particiona(arr, low, high);
        quickSort(arr, low, pi-1);
        quickSort(arr, pi+1, high);
    }
}

/* Insertion Sort */
void insertionSort(Personagem arr[], int n) {
    for (int i=1;i<n;i++) {
        Personagem key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].iniciativa < key.iniciativa) {
            arr[j+1] = arr[j];
            j--;
        }
        arr[j+1] = key;
    }
}

void ordenarLista() {
    if (qtd <= 1) return;

    if (metodo_ordenacao == 0)
        quickSort(lista, 0, qtd-1);
    else
        insertionSort(lista, qtd);
}

/* ------------------ Arquivo .txt ------------------ */

void carregarDeArquivo(const char *caminho) {
    FILE *f = fopen(caminho, "r");
    if (!f) {
        printf("Erro ao abrir arquivo.\n");
        return;
    }

    char linha[256];
    while (fgets(linha, sizeof(linha), f)) {
        linha[strcspn(linha, "\n")] = '\0';

        char *nome = strtok(linha, ";");
        char *nivelS = strtok(NULL, ";");
        char *dadoS = strtok(NULL, ";");

        if (!nome || !nivelS || !dadoS) continue;

        int nivel = atoi(nivelS);

        for (int i=0;i<(int)strlen(dadoS);i++)
            dadoS[i] = tolower(dadoS[i]);

        TipoDado d;
        if      (!strcmp(dadoS,"d4"))  d = D4;
        else if (!strcmp(dadoS,"d6"))  d = D6;
        else if (!strcmp(dadoS,"d8"))  d = D8;
        else if (!strcmp(dadoS,"d10")) d = D10;
        else if (!strcmp(dadoS,"d12")) d = D12;
        else                            d = D20;

        adicionarPersonagem(nome, nivel, d);
    }
    fclose(f);
}

/* ------------------ Menus auxiliares ------------------ */

void menuAdicionarPersonagem() {
    char nome[MAX_NOME];
    lerString("Nome: ", nome, MAX_NOME);
    int nivel = lerInteiro("Nível (1-20): ", 1, 20);
    TipoDado d = lerDado();

    if (adicionarPersonagem(nome, nivel, d))
        printf("Adicionado!\n");
}

void menuRemoverPersonagem() {
    char nome[MAX_NOME];
    lerString("Nome do personagem a remover: ", nome, MAX_NOME);

    int idx = buscarPorNome(nome);
    if (idx == -1) printf("Não encontrado.\n");
    else {
        removerPersonagemPorIndice(idx);
        printf("Removido.\n");
    }
}

void menuCarregarArquivo() {
    char path[256];
    lerString("Caminho do arquivo .txt: ", path, 256);
    carregarDeArquivo(path);
}

void menuAlterarMetodo() {
    printf("Método atual: %s\n",
           metodo_ordenacao==0 ? "QuickSort" : "Insertion Sort");
    int op = lerInteiro("1=QuickSort, 2=Insertion Sort: ", 1, 2);
    metodo_ordenacao = (op==1 ? 0 : 1);
}

/* ------------------ Combate ------------------ */

void iniciarCombate() {
    if (qtd == 0) {
        printf("Nenhum personagem.\n");
        return;
    }

    int turno = 1;
    int op;

    while (1) {
        printf("\n===== TURNO %d =====\n", turno);

        recalcularIniciativas();
        ordenarLista();
        listarTodos();

        printf("\n1) Próximo turno\n");
        printf("2) Adicionar personagem\n");
        printf("3) Remover personagem\n");
        printf("4) Encerrar combate\n");

        op = lerInteiro("Opção: ", 1, 4);

        if (op == 1) turno++;
        else if (op == 2) menuAdicionarPersonagem();
        else if (op == 3) menuRemoverPersonagem();
        else break;
    }
}
