#ifndef IPC_H
#define IPC_H

#include <pthread.h>

// 1. Definicao da Estrutura de Estado (Memoria Compartilhada)
typedef struct {
    int vagas_livres;
    int total_vagas;
    int cancela_entrada_aberta;
    int cancela_saida_aberta;
    pthread_mutex_t mutex_estado;
    pthread_cond_t cond_sensor_entrada;
    pthread_cond_t cond_sensor_saida;
} EstadoEstacionamento;

// 2. Definicao da Estrutura da Fila
#define TAMANHO_FILA_LOG 50
#define TAMANHO_MSG_LOG 256

typedef struct {
    char buffer[TAMANHO_FILA_LOG][TAMANHO_MSG_LOG];
    int in, out, contador;
    pthread_mutex_t mutex;
    pthread_cond_t nao_vazia;
    pthread_cond_t nao_cheia;
} FilaDeLogs;

// 3. Prototipos das Funcoes da Fila (Usam a struct definida acima)
void fila_log_init(FilaDeLogs *fila);
void fila_log_push(FilaDeLogs *fila, const char *msg);
void fila_log_pop(FilaDeLogs *fila, char *msg_out);
void fila_log_destroy(FilaDeLogs *fila);

#endif