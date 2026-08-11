#ifndef FUNCOES3_H
#define FUNCOES3_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

union resultado {
    char placar[10];      // ex: "2x1"
    int publico_esperado;
};

union fase_jogo {
    char fase[30];
    char vencedor[15];
};

struct data {
    short dia;
    short mes;
    int ano; 
};

struct horario {
    int hora;
    int minuto;
};

struct evento {
    struct data dia_de_realizacao;
    struct horario horario_inicio;
    struct horario horario_fim;
    char descricao[100];
    char local[30];
    union resultado resultado;
    union fase_jogo fase_jogo;
};

int validaHorario(int hora, int minuto);
void ExibirMenu();
void novoEvento(struct evento **agenda, int *tamanho);
void apresentarEventos(struct evento *agenda, int tamanho);
void pesquisarEventoPorData(struct evento *agenda, int tamanho);
void pesquisarEventoPorTimes(struct evento *agenda, int tamanho);
void removerEvento(struct evento **agenda, int *tamanho);
void salvarEventos(struct evento *agenda, int tamanho, const char *nomeArquivo);
void carregarEventos(struct evento **agenda, int *tamanho, const char *nomeArquivo);
int jogoJaAconteceu(struct evento *ev);
int eventoJaExiste(struct evento *agenda, int tamanho, struct evento *novo);
void exibirMemoriaUsada(int tamanho);
void ordenarEventos(struct evento *agenda, int tamanho);


#endif