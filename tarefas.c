#include "tarefas.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <windows.h> // Para Sleep

void* tarefa_log(void* arg) {
    ArgsTarefaLog *args = (ArgsTarefaLog *)arg;
    FILE *fp = fopen(args->config->arquivo_log, "a");
    if (!fp) return NULL;
    
    printf("[Log] Iniciado.\n");
    char msg[TAMANHO_MSG_LOG];
    
    while (1) {
        fila_log_pop(args->fila, msg);
        if (strcmp(msg, "SHUTDOWN") == 0) break;
        fprintf(fp, "[LOG] %s\n", msg);
        fflush(fp);
    }
    fclose(fp);
    return NULL;
}

void* tarefa_monitor(void* arg) {
    ArgsTarefasControle *args = (ArgsTarefasControle *)arg;
    char buffer[TAMANHO_MSG_LOG];
    
    while(1) {
        Sleep(args->config->tempo_verificacao_ms);
        
        pthread_mutex_lock(&args->estado->mutex_estado);
        int v = args->estado->vagas_livres;
        int t = args->estado->total_vagas;
        pthread_mutex_unlock(&args->estado->mutex_estado);
        
        snprintf(buffer, sizeof(buffer), "MONITOR: Vagas livres: %d/%d", v, t);
        fila_log_push(args->fila_logs, buffer);
    }
    return NULL;
}

void* tarefa_atuacao_cancela(void* arg) {
    ArgsCancela *args = (ArgsCancela*)arg;
    Sleep(3000); // Simula 3 segundos aberta
    
    pthread_mutex_lock(&args->estado->mutex_estado);
    if (args->tipo_cancela == 0) {
        args->estado->cancela_entrada_aberta = 0;
        fila_log_push(args->fila_logs, "ATUACAO: Cancela ENTRADA fechada.");
    } else {
        args->estado->cancela_saida_aberta = 0;
        fila_log_push(args->fila_logs, "ATUACAO: Cancela SAIDA fechada.");
    }
    pthread_mutex_unlock(&args->estado->mutex_estado);
    
    free(args); // Libera a memoria do argumento
    return NULL;
}

void* tarefa_sensor_entrada(void* arg) {
    ArgsTarefasControle *args = (ArgsTarefasControle *)arg;
    char buffer[TAMANHO_MSG_LOG];
    
    pthread_mutex_lock(&args->estado->mutex_estado);
    while(1) {
        pthread_cond_wait(&args->estado->cond_sensor_entrada, &args->estado->mutex_estado);
        
        if (args->estado->vagas_livres > 0) {
            args->estado->vagas_livres--;
            args->estado->cancela_entrada_aberta = 1;
            
            snprintf(buffer, sizeof(buffer), "ENTRADA: Carro entrou. Vagas: %d", args->estado->vagas_livres);
            fila_log_push(args->fila_logs, buffer);
            
            // Lanca thread para fechar a cancela
            pthread_t t;
            ArgsCancela *ac = malloc(sizeof(ArgsCancela));
            ac->estado = args->estado; 
            ac->fila_logs = args->fila_logs; 
            ac->tipo_cancela = 0;
            pthread_create(&t, NULL, tarefa_atuacao_cancela, ac);
            pthread_detach(t);
        } else {
            fila_log_push(args->fila_logs, "ENTRADA: RECUSADA (LOTADO).");
        }
    }
    pthread_mutex_unlock(&args->estado->mutex_estado);
    return NULL;
}

void* tarefa_sensor_saida(void* arg) {
    ArgsTarefasControle *args = (ArgsTarefasControle *)arg;
    char buffer[TAMANHO_MSG_LOG];
    
    pthread_mutex_lock(&args->estado->mutex_estado);
    while(1) {
        pthread_cond_wait(&args->estado->cond_sensor_saida, &args->estado->mutex_estado);
        
        if (args->estado->vagas_livres < args->estado->total_vagas) {
            args->estado->vagas_livres++;
            args->estado->cancela_saida_aberta = 1;
            
            snprintf(buffer, sizeof(buffer), "SAIDA: Carro saiu. Vagas: %d", args->estado->vagas_livres);
            fila_log_push(args->fila_logs, buffer);

            pthread_t t;
            ArgsCancela *ac = malloc(sizeof(ArgsCancela));
            ac->estado = args->estado; 
            ac->fila_logs = args->fila_logs; 
            ac->tipo_cancela = 1;
            pthread_create(&t, NULL, tarefa_atuacao_cancela, ac);
            pthread_detach(t);
        }
    }
    pthread_mutex_unlock(&args->estado->mutex_estado);
    return NULL;
}