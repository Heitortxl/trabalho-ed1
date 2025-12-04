#ifndef PERSONAGEM_H
#define PERSONAGEM_H

#include <stdbool.h>

#define MAX_PERSONAGENS 50
#define MAX_NOME 100

/* Tipos de dado de iniciativa */
typedef enum {
    D4=4, D6=6, D8=8, D10=10, D12=12, D20=20
} TipoDado;

/* Estrutura do personagem */
typedef struct {
    char nome[MAX_NOME];
    int nivel;
    TipoDado dado;
    int iniciativa;
} Personagem;

/* Lista estática global */
extern Personagem lista[MAX_PERSONAGENS];
extern int qtd;

/* Algoritmo selecionado: 0=QuickSort, 1=InsertionSort */
extern int metodo_ordenacao;

/* --- Funções expostas pelo módulo personagem.c --- */

/* CRUD básico */
bool adicionarPersonagem(const char *nome, int nivel, TipoDado dado);
bool removerPersonagemPorIndice(int idx);
int buscarPorNome(const char *nome);

/* Entrada e utilitários */
void lerString(const char *prompt, char *dest, int maxlen);
int lerInteiro(const char *prompt, int minv, int maxv);
TipoDado lerDado();

/* Exibição */
void listarTodos();
void mostrarPersonagem(const Personagem *p, int idx);

/* Iniciativa */
void recalcularIniciativas();

/* Ordenação */
void ordenarLista();

/* Arquivo .txt */
void carregarDeArquivo(const char *caminho);

/* Menus auxiliares */
void menuAdicionarPersonagem();
void menuRemoverPersonagem();
void menuCarregarArquivo();
void menuAlterarMetodo();

/* Combate */
void iniciarCombate();

#endif
