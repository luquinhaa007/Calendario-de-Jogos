#include <stdio.h>
#include <stdlib.h>
#include "funcoes3.c"
#define ARQUIVO_DADOS "dados3.txt"

int main() {
    struct evento *agenda = NULL;
    int tamanhoAgenda = 0;
    int opcao;

    carregarEventos(&agenda, &tamanhoAgenda, ARQUIVO_DADOS);
    if (tamanhoAgenda > 0) {
        printf("%d jogo(s) carregado(s) do arquivo.\n", tamanhoAgenda);
        exibirMemoriaUsada(tamanhoAgenda);
    }

    do {
        ExibirMenu();
        printf("Digite a opcao desejada: ");
        scanf("%d", &opcao);
        if (opcao < 1 || opcao > 6)
            printf("Opcao invalida, tente novamente!\n");
    } while (opcao < 1 || opcao > 6);

    while (opcao != 6) {
        switch (opcao) {
        case 1:
            novoEvento(&agenda, &tamanhoAgenda);
            salvarEventos(agenda, tamanhoAgenda, ARQUIVO_DADOS);
            exibirMemoriaUsada(tamanhoAgenda);
            break;
        case 2:
            apresentarEventos(agenda, tamanhoAgenda);
            break;
        case 3:
            pesquisarEventoPorData(agenda, tamanhoAgenda);
            break;
        case 4:
            pesquisarEventoPorTimes(agenda, tamanhoAgenda);
            break;
        case 5:
            removerEvento(&agenda, &tamanhoAgenda);
            salvarEventos(agenda, tamanhoAgenda, ARQUIVO_DADOS);
            exibirMemoriaUsada(tamanhoAgenda);
            break;
        default:
            break;
        }

        do {
            ExibirMenu();
            printf("Digite a opcao desejada: ");
            scanf("%d", &opcao);
            if (opcao < 1 || opcao > 6)
                printf("Opcao invalida, tente novamente!\n");
        } while (opcao < 1 || opcao > 6);
        
    }
    printf("Saindo...\n");
    free(agenda);
    return 0;
}
