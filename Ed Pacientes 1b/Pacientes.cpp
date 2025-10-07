#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define MAXPACIENTES 100
#include "tadFilaCircularComPrioridade.h"

//joão guilherme desotti 262228327

int LerArquivo(char nomeArq[50], TpElemento pacientes[]) {
    int cont = 0; 
    FILE *Ptr = fopen("Pacientes.txt", "r");
    if (Ptr == NULL) {
        printf("Erro de abertura!\n");
        return 0;
    }
    while (fscanf(Ptr, "%[^;];%d;%d\n", pacientes[cont].nome, &pacientes[cont].id, &pacientes[cont].prioridade) != EOF) {
        pacientes[cont].entrada = -1;
        cont++;
    }
    fclose(Ptr);
    return cont;
}

void simulacao(TpElemento pacientes[], int totalPacientes) {
    TpFila f;
    inicializar(f);
    srand(time(NULL));

    int ut = 0, i = 0, atendimentoRestante = 0;
    int atendidos = 0, tempoTotalEspera = 0;

    clrscr();
    textcolor(WHITE);
    gotoxy(25, 1); cprintf("=== SIMULACAO DE ATENDIMENTO ===");

    // Inserir primeiro paciente
    if (totalPacientes > 0) {
        pacientes[0].entrada = 0;
        inserir(f, pacientes[0]);
        i = 1;
    }

    while (!vazia(f.quantidade) || i < totalPacientes) {
        ut++;

        if (ut % 3 == 0 && i < totalPacientes) {
            pacientes[i].entrada = ut;
            inserir(f, pacientes[i]);
            gotoxy(5, 4); textcolor(LIGHTGREEN);
            cprintf("UT %d -> Paciente %s (id=%d, prio=%d) entrou na fila   ",
                    ut, pacientes[i].nome, pacientes[i].id, pacientes[i].prioridade);
            i++;
        }

        
        if (atendimentoRestante > 0) {
            atendimentoRestante--;
        } else if (!vazia(f.quantidade)) {
            TpElemento paciente = excluir(f);
            atendimentoRestante = (rand() % 4) + 3; 
            gotoxy(5, 6); textcolor(LIGHTCYAN);
            cprintf("UT %d -> Atendendo %s (id=%d, prio=%d) | %d ut restantes   ",
                    ut, paciente.nome, paciente.id, paciente.prioridade, atendimentoRestante);
            atendidos++;
            tempoTotalEspera += (ut - paciente.entrada);
        }

        
        gotoxy(20, 20); textcolor(YELLOW);
        cprintf("Atendidos: %d | Tempo Atual: %d ut", atendidos, ut);

        gotoxy(20, 22); textcolor(RED);
        cprintf("Pressione ESC para encerrar a simulacao.");

        gotoxy(20, 24); textcolor(WHITE);
        cprintf("Desenvolvido por Joao Guilherme");

        Sleep(200);

        if (kbhit() && getch() == 27) break;
    }

    gotoxy(20, 10); textcolor(LIGHTMAGENTA);
    cprintf("=== RESULTADOS ===");
    gotoxy(20, 12); cprintf("Total atendidos: %d", atendidos);
    if (atendidos > 0) {
        float media = (float)tempoTotalEspera / atendidos;
        gotoxy(20, 13); cprintf("Tempo medio de espera: %.2f ut", media);
    }
    gotoxy(20, 15); cprintf("Pressione qualquer tecla para sair...");
    getch();
}

int main() {
    TpElemento pacientes[MAXPACIENTES];
    char nomeArq[] = "Pacientes.txt";
    int total = LerArquivo(nomeArq, pacientes);
    simulacao(pacientes, total);
    return 0;
}

