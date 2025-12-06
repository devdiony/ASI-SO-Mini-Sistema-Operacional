#ifndef TAREFAS_H
#define TAREFAS_H

#include "ipc.h"
#include "config.h"

// Estruturas de argumentos para as threads
typedef struct {
    Configuracao *config;
    FilaDeLogs *fila_logs;
    EstadoEstacionamento *estado;
} ArgsTarefasControle;

typedef struct {
    Configuracao *config;
    FilaDeLogs *fila;
} ArgsTarefaLog;

typedef struct {
    EstadoEstacionamento *estado;
    FilaDeLogs *fila_logs;
    int tipo_cancela; // 0=Entrada, 1=Saida
} ArgsCancela;

// Funcoes das Threads
void* tarefa_log(void* arg);
void* tarefa_monitor(void* arg);
void* tarefa_sensor_entrada(void* arg);
void* tarefa_sensor_saida(void* arg);
void* tarefa_atuacao_cancela(void* arg);

#endif