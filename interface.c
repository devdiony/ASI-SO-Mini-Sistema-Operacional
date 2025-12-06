#include "interface.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

void executar_interface(EstadoEstacionamento *estado, FilaDeLogs *fila_logs) {
    char comando[10];
    
    while (1) {
        // Regiao Critica para leitura
        pthread_mutex_lock(&estado->mutex_estado);
        int vagas = estado->vagas_livres;
        int total = estado->total_vagas;
        int entra = estado->cancela_entrada_aberta;
        int sai = estado->cancela_saida_aberta;
        pthread_mutex_unlock(&estado->mutex_estado);

        system("cls");
        printf("\n=======================================================\n");
        printf("||      ASI-SO: ESTACIONAMENTO INTELIGENTE           ||\n");
        printf("=======================================================\n");
        printf("||  STATUS DO SISTEMA                                ||\n");
        printf("||  [VAGAS LIVRES]: %03d / %03d                        ||\n", vagas, total);
        printf("||  [CANCELA ENT.]: %-8s                         ||\n", entra ? "ABERTA" : "FECHADA");
        printf("||  [CANCELA SAI.]: %-8s                         ||\n", sai ? "ABERTA" : "FECHADA");
        printf("=======================================================\n");
        printf("||  COMANDOS: (e)ntrada  (s)aida  (q)uit             ||\n");
        printf("=======================================================\n");
        printf("Opcao > ");

        if (fgets(comando, sizeof(comando), stdin) == NULL) break;

        if (comando[0] == 'q') {
            break;
        } 
        else if (comando[0] == 'e') {
            pthread_cond_signal(&estado->cond_sensor_entrada);
        } 
        else if (comando[0] == 's') {
            pthread_cond_signal(&estado->cond_sensor_saida);
        }
        
        Sleep(100); 
    }
}