#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "personagem.h"

int main() {
    srand(time(NULL));

    int opc;

    while (1) {
        printf("\n======= Sistema de Iniciativa (ED1 - C) =======\n");
        printf("Personagens: %d/%d\n", qtd, MAX_PERSONAGENS);
        printf("Método de ordenação: %s\n",
               metodo_ordenacao==0 ? "QuickSort" : "Insertion Sort");

        printf("\n1) Adicionar personagem\n");
        printf("2) Remover personagem\n");
        printf("3) Carregar personagens de arquivo\n");
        printf("4) Escolher método de ordenação\n");
        printf("5) Iniciar combate\n");
        printf("6) Listar personagens\n");
        printf("7) Sair\n");

        opc = lerInteiro("Opção: ", 1, 7);

        switch (opc) {
            case 1: menuAdicionarPersonagem(); break;
            case 2: menuRemoverPersonagem(); break;
            case 3: menuCarregarArquivo(); break;
            case 4: menuAlterarMetodo(); break;
            case 5: iniciarCombate(); break;
            case 6: listarTodos(); break;
            case 7: printf("Encerrando...\n"); return 0;
        }
    }

    return 0;
}
