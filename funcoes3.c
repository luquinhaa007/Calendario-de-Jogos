#include "funcoes3.h"
#include <time.h>

int jogoJaAconteceu(struct evento *ev) {
    time_t agora = time(NULL);
    struct tm *t = localtime(&agora);

    int anoAtual = t->tm_year + 1900;
    int mesAtual = t->tm_mon + 1;
    int diaAtual = t->tm_mday;
    int horaAtual = t->tm_hour;
    int minAtual  = t->tm_min;

    // compara ano, mes, dia, hora, minuto em cascata
    if (ev->dia_de_realizacao.ano != anoAtual)
        return ev->dia_de_realizacao.ano < anoAtual;
    if (ev->dia_de_realizacao.mes != mesAtual)
        return ev->dia_de_realizacao.mes < mesAtual;
    if (ev->dia_de_realizacao.dia != diaAtual)
        return ev->dia_de_realizacao.dia < diaAtual;
    if (ev->horario_fim.hora != horaAtual)
        return ev->horario_fim.hora < horaAtual;
    return ev->horario_fim.minuto < minAtual;
}

int eventoJaExiste(struct evento *agenda, int tamanho, struct evento *novo) {
    for (int i = 0; i < tamanho; i++) {
        if (agenda[i].dia_de_realizacao.dia == novo->dia_de_realizacao.dia &&
            agenda[i].dia_de_realizacao.mes == novo->dia_de_realizacao.mes &&
            agenda[i].dia_de_realizacao.ano == novo->dia_de_realizacao.ano &&
            agenda[i].horario_inicio.hora == novo->horario_inicio.hora &&
            agenda[i].horario_inicio.minuto == novo->horario_inicio.minuto &&
            strcmp(agenda[i].descricao, novo->descricao) == 0) {
            return 1;
        }
    }
    return 0;
}

int compararEventos(const void *a, const void *b) {
    const struct evento *e1 = (const struct evento *)a;
    const struct evento *e2 = (const struct evento *)b;

    if (e1->dia_de_realizacao.ano != e2->dia_de_realizacao.ano)
        return e1->dia_de_realizacao.ano - e2->dia_de_realizacao.ano;
    if (e1->dia_de_realizacao.mes != e2->dia_de_realizacao.mes)
        return e1->dia_de_realizacao.mes - e2->dia_de_realizacao.mes;
    if (e1->dia_de_realizacao.dia != e2->dia_de_realizacao.dia)
        return e1->dia_de_realizacao.dia - e2->dia_de_realizacao.dia;
    if (e1->horario_inicio.hora != e2->horario_inicio.hora)
        return e1->horario_inicio.hora - e2->horario_inicio.hora;
    if (e1->horario_inicio.minuto != e2->horario_inicio.minuto)
        return e1->horario_inicio.minuto - e2->horario_inicio.minuto;
    return strcmp(e1->descricao, e2->descricao);
}

void ordenarEventos(struct evento *agenda, int tamanho) {
    qsort(agenda, tamanho, sizeof(struct evento), compararEventos);
}

short int eventosEncontrados = 0;

int validaHorario(int hora, int minuto) {
    if (hora < 0 || hora > 23 || minuto < 0 || minuto > 59) {
        printf("Horario invalido. Tente novamente.\n");
        return 0; // Horário inválido
    }
    return 1; // Horário válido
}

void ExibirMenu() {
    printf("\n1. Novo evento\n");
    printf("2. Listar eventos\n");
    printf("3. Buscar eventos por data\n");
    printf("4. Buscar eventos por times\n");
    printf("5. Excluir evento\n");
    printf("6. Sair\n");
}

int validaData(int dia, int mes, int ano) {
    if (ano < 0) {
        printf("Ano invalido!\n");
        return 0;
    }
    if (mes < 1 || mes > 12) {
        printf("Mes invalido!\n");
        return 0;
    }
    if (dia < 1 || dia > 31) {
        printf("Dia invalido!\n");
        return 0;
    }
    if ((mes == 4 || mes == 6 || mes == 9 || mes == 11) && dia > 30) {
        printf("Dia invalido para o mes!\n");
        return 0;
    }
    if (mes == 2) {
        if (dia > 28) {
            printf("Dia invalido para o mes de fevereiro!\n");
            return 0;
        }
    }
    return 1;
}

void novoEvento(struct evento **agenda, int *tamanho) {
    int dataValida, horarioValido;
    *agenda = realloc(*agenda, (*tamanho + 1) * sizeof(struct evento));
        if (*agenda == NULL) {
            printf("Erro ao alocar memória");
            exit(1);
        }
    struct evento *novo = &(*agenda)[*tamanho];

    do {
        printf("Digite o dia do jogo (dd/mm/aa):\n");
        scanf("%hd/%hd/%d", &novo->dia_de_realizacao.dia,
                            &novo->dia_de_realizacao.mes,
                            &novo->dia_de_realizacao.ano );
        dataValida = validaData(novo->dia_de_realizacao.dia, novo->dia_de_realizacao.mes, novo->dia_de_realizacao.ano);

    }   while (!dataValida);

    do {
        printf("Digite o horario de inicio do jogo (hh:mm):\n");
        scanf("%d:%d", &novo->horario_inicio.hora, &novo->horario_inicio.minuto);
        horarioValido = validaHorario(novo->horario_inicio.hora, novo->horario_inicio.minuto);
    }   while (!horarioValido);


    do {
        printf("Digite o horario de fim do jogo (hh:mm):\n");
        scanf("%d:%d", &novo->horario_fim.hora, &novo->horario_fim.minuto);
        horarioValido = validaHorario(novo->horario_fim.hora, novo->horario_fim.minuto);
    }   while (!horarioValido);



    while (getchar() != '\n'); // limpa o \n do último scanf

    do {
        printf("Digite os times que disputarao(ram) o jogo (Time1 x Time2):\n");
        fgets(novo->descricao, 100, stdin);
    } while (novo->descricao[0] == '\n');
        novo->descricao[strcspn(novo->descricao, "\n")] = '\0';

        if (eventoJaExiste(*agenda, *tamanho, novo)) {
            printf("Este evento ja esta cadastrado na agenda!\n");
            return;
        }

        if (jogoJaAconteceu(novo)) {
        printf("Este jogo ja aconteceu. Digite o placar: ");
        fgets(novo->resultado.placar, 10, stdin);
        novo->resultado.placar[strcspn(novo->resultado.placar, "\n")] = '\0';
    }
       else {
        printf("Digite o publico esperado para o jogo: ");
        scanf("%d", &novo->resultado.publico_esperado);
        while (getchar() != '\n');
       }


    do {
        printf("Digite o local do jogo:\n");
        fgets(novo->local, 30, stdin);
    }   while (novo->local[0] == '\n');
    novo->local[strcspn(novo->local, "\n")] = '\0';

    if (jogoJaAconteceu(novo)) {
        printf("Digite o time vencedor (ou 'Empate'): ");
        fgets(novo->fase_jogo.vencedor, 15, stdin);
        novo->fase_jogo.vencedor[strcspn(novo->fase_jogo.vencedor, "\n")] = '\0';
    } else {
        printf("Digite a fase do campeonato (ex: Quartas de final): ");
        fgets(novo->fase_jogo.fase, 30, stdin);
        novo->fase_jogo.fase[strcspn(novo->fase_jogo.fase, "\n")] = '\0';
    }
    printf("Jogo cadastrado!\n");

    (*tamanho)++;
    ordenarEventos(*agenda, *tamanho);
}

void apresentarEventos(struct evento *agenda, int tamanho) {
    if(tamanho == 0) {
        printf("Nenhum Jogo cadastrado\n");
        return;
    }
    struct evento *p = agenda;
    struct evento *fim = agenda + tamanho;
    int i = 1;
    while(p < fim) {
        printf("\n--- Jogo [%d]\n", i);
        printf("Data: %02d/%02d/%d\n", p->dia_de_realizacao.dia,
                                       p->dia_de_realizacao.mes,
                                       p->dia_de_realizacao.ano);
        printf("Inicio: %02d:%02d\n", p->horario_inicio.hora,
                                      p->horario_inicio.minuto);
        printf("Fim: %02d:%02d\n", p->horario_fim.hora, p->horario_fim.minuto);
        printf("Jogo: %s\n", p->descricao);
        if (jogoJaAconteceu(p)) {
            printf("Placar: %s\n", p->resultado.placar);
        }
        else {
            printf("Publico esperado: %d\n", p->resultado.publico_esperado);
        }
        printf("Local: %s\n", p->local);
        if (jogoJaAconteceu(p)) {
            printf("Vencedor: %s\n", p->fase_jogo.vencedor);
        } else {
            printf("Fase: %s\n", p->fase_jogo.fase);
        }
        p++;
        i++;
    }
}

void pesquisarEventoPorData(struct evento *agenda, int tamanho){
    if (tamanho == 0) {
        printf("Nenhum jogo cadastrado.\n");
        return;
    }

    printf("Digite a data do jogo (dd/mm/aa): ");
    short diaBusca, mesBusca;
    int anoBusca;
    scanf("%hd/%hd/%d", &diaBusca, &mesBusca, &anoBusca);
    for (int i = 0; i < tamanho; i++){
        if (agenda[i].dia_de_realizacao.dia == diaBusca && agenda[i].dia_de_realizacao.mes == mesBusca && agenda[i].dia_de_realizacao.ano == anoBusca){
            eventosEncontrados++;
            printf("\n--- Jogo [%d]\n", i);
            printf("Data: %02d/%02d/%d\n", agenda[i].dia_de_realizacao.dia,
                                       agenda[i].dia_de_realizacao.mes,
                                       agenda[i].dia_de_realizacao.ano);
            printf("Inicio: %02d:%02d\n", agenda[i].horario_inicio.hora,
                                      agenda[i].horario_inicio.minuto);
            printf("Fim: %02d:%02d\n", agenda[i].horario_fim.hora, agenda[i].horario_fim.minuto);
            printf("Jogo: %s\n", agenda[i].descricao);
            if (jogoJaAconteceu(&agenda[i])) {
                printf("Placar: %s\n", agenda[i].resultado.placar);
            }
            else {
                 printf("Publico esperado: %d\n", agenda[i].resultado.publico_esperado);
            }
            printf("Local: %s\n", agenda[i].local);
        }
    }
    if (eventosEncontrados == 0) {
        printf("\nNenhum jogo com essa data foi encontrado. Tente novamente, ou cadastre um jogo!\n");
    }
    eventosEncontrados = 0;
}

void pesquisarEventoPorTimes(struct evento *agenda, int tamanho) {
    if (tamanho == 0) {
        printf("Nenhum jogo cadastrado.\n");
        return;
    }

    char descricaoBusca[100];
    printf("Escreva os times (Time1 x Time2) do jogo de busca: ");
    while (getchar() != '\n');
    fgets(descricaoBusca, 100, stdin);
    descricaoBusca[strcspn(descricaoBusca, "\n")] = '\0';

    for (int i = 0; i < tamanho; i++){
        if (strcmp(agenda[i].descricao, descricaoBusca) == 0) {
            eventosEncontrados++;
            printf("\n--- Jogo [%d]\n", i);
            printf("Data: %02d/%02d/%d\n", agenda[i].dia_de_realizacao.dia,
                                       agenda[i].dia_de_realizacao.mes,
                                       agenda[i].dia_de_realizacao.ano);
            printf("Inicio: %02d:%02d\n", agenda[i].horario_inicio.hora,
                                      agenda[i].horario_inicio.minuto);
            printf("Fim: %02d:%02d\n", agenda[i].horario_fim.hora, agenda[i].horario_fim.minuto);
            printf("Jogo: %s\n", agenda[i].descricao);
            if (jogoJaAconteceu(&agenda[i])) {
                printf("Placar: %s\n", agenda[i].resultado.placar);
            }
            else {
                 printf("Publico esperado: %d\n", agenda[i].resultado.publico_esperado);
            }
            printf("Local: %s\n", agenda[i].local);
        }
        }
    if (eventosEncontrados == 0) {
        printf("\nNenhum jogo encontrado com essa descricao. Tente novamente ou cadastre um jogo!\n");
    }
    eventosEncontrados = 0;
    }

void salvarEventos(struct evento *agenda, int tamanho, const char *nomeArquivo) {
    FILE *arquivo = fopen(nomeArquivo, "w");
    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo para salvar.\n");
        return;
    }
    for (int i = 0; i < tamanho; i++) {
        fprintf(arquivo, "%02hd/%02hd/%02d\n",
                agenda[i].dia_de_realizacao.dia,
                agenda[i].dia_de_realizacao.mes,
                agenda[i].dia_de_realizacao.ano);
        fprintf(arquivo, "%02d:%02d\n",
                agenda[i].horario_inicio.hora,
                agenda[i].horario_inicio.minuto);
        fprintf(arquivo, "%02d:%02d\n",
                agenda[i].horario_fim.hora,
                agenda[i].horario_fim.minuto);
        fprintf(arquivo, "%s\n", agenda[i].descricao);
        if (jogoJaAconteceu(&agenda[i])) {
            fprintf(arquivo, "%s\n", agenda[i].resultado.placar);
        }
        else {
            fprintf(arquivo, "%d\n", agenda[i].resultado.publico_esperado);
        }
        fprintf(arquivo, "%s\n", agenda[i].local);
        if (jogoJaAconteceu(&agenda[i])) {
            fprintf(arquivo, "%s\n", agenda[i].fase_jogo.vencedor);
        } else {
            fprintf(arquivo, "%s\n", agenda[i].fase_jogo.fase);
        }
        fprintf(arquivo, "---\n");
    }
    fclose(arquivo);
}

void carregarEventos(struct evento **agenda, int *tamanho, const char *nomeArquivo) {
    FILE *arquivo = fopen(nomeArquivo, "r");
    if (arquivo == NULL) {
        return; // arquivo ainda não existe, tudo bem
    }
    char linha[100];
    while (1) {
        *agenda = realloc(*agenda, (*tamanho + 1) * sizeof(struct evento));
        if (*agenda == NULL) {
            printf("Erro ao alocar memoria.\n");
            exit(1);
        }
        struct evento *ev = &(*agenda)[*tamanho];

        if (fscanf(arquivo, "%hd/%hd/%d\n",
                   &ev->dia_de_realizacao.dia,
                   &ev->dia_de_realizacao.mes,
                   &ev->dia_de_realizacao.ano) != 3) break;

        if (fscanf(arquivo, "%d:%d\n",
                   &ev->horario_inicio.hora,
                   &ev->horario_inicio.minuto) != 2) break;

        if (fscanf(arquivo, "%d:%d\n",
                   &ev->horario_fim.hora,
                   &ev->horario_fim.minuto) != 2) break;

        if (fgets(ev->descricao, 100, arquivo) == NULL) break;
        ev->descricao[strcspn(ev->descricao, "\n")] = '\0';

        if (jogoJaAconteceu(ev)) {
            if (fgets(ev->resultado.placar, 10, arquivo) == NULL) break;
            ev->resultado.placar[strcspn(ev->resultado.placar, "\n")] = '\0';
        }
        else {
            if (fscanf(arquivo, "%d\n", &ev->resultado.publico_esperado) != 1) break;
        }

        if (fgets(ev->local, 30, arquivo) == NULL) break;
        ev->local[strcspn(ev->local, "\n")] = '\0';

        if (jogoJaAconteceu(ev)) {
            if (fgets(ev->fase_jogo.vencedor, 15, arquivo) == NULL) break;
            ev->fase_jogo.vencedor[strcspn(ev->fase_jogo.vencedor, "\n")] = '\0';
        } else {
            if (fgets(ev->fase_jogo.fase, 30, arquivo) == NULL) break;
            ev->fase_jogo.fase[strcspn(ev->fase_jogo.fase, "\n")] = '\0';
        }

        // consome o separador "---"
        fgets(linha, sizeof(linha), arquivo);

        (*tamanho)++;
    }
    fclose(arquivo);

    ordenarEventos(*agenda, *tamanho);
}

void removerEvento(struct evento **agenda, int *tamanho) {
    apresentarEventos(*agenda, *tamanho);
    if (*tamanho == 0) { 
        printf("Nenhum Jogo cadastrado\n");
        return;
    }
    else {
        int indiceRemover;
        printf("Digite o numero do jogo que deseja remover: ");
        scanf("%d", &indiceRemover);
        if (indiceRemover < 1 || indiceRemover > *tamanho) {
            printf("Indice invalido. Tente novamente.\n");
            return;
        }
        if (jogoJaAconteceu(&(*agenda)[indiceRemover - 1])) {
            printf("Nao e permitido remover um jogo ja realizado!\n");
            return;
        }
        for (int i = indiceRemover - 1; i < *tamanho - 1; i++) {
            (*agenda)[i] = (*agenda)[i + 1];
        }
        (*tamanho)--;
        *agenda = realloc(*agenda, (*tamanho) * sizeof(struct evento));
        if (*agenda == NULL && *tamanho > 0) {
            printf("Erro ao alocar memoria");
            exit(1);
        }
        printf("Jogo removido!\n");
    }
}

void exibirMemoriaUsada(int tamanho) {
    size_t total = tamanho * sizeof(struct evento);
    printf("\nMemoria usada pela agenda: %zu bytes (%d evento(s) x %zu bytes cada)\n",
           total, tamanho, sizeof(struct evento));
}