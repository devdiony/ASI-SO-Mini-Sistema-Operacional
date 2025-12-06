#include "ipc.h"
#include <string.h>
#include <stdio.h>
#include <pthread.h>

void fila_log_init(FilaDeLogs *fila) {
    fila->in = 0;
    fila->out = 0;
    fila->contador = 0;
    pthread_mutex_init(&fila->mutex, NULL);
    pthread_cond_init(&fila->nao_vazia, NULL);
    pthread_cond_init(&fila->nao_cheia, NULL);
}

void fila_log_push(FilaDeLogs *fila, const char *msg) {
    pthread_mutex_lock(&fila->mutex);
    while (fila->contador == TAMANHO_FILA_LOG)
        pthread_cond_wait(&fila->nao_cheia, &fila->mutex);

    strncpy(fila->buffer[fila->in], msg, TAMANHO_MSG_LOG - 1);
    fila->buffer[fila->in][TAMANHO_MSG_LOG - 1] = '\0';
    fila->in = (fila->in + 1) % TAMANHO_FILA_LOG;
    fila->contador++;

    pthread_cond_signal(&fila->nao_vazia);
    pthread_mutex_unlock(&fila->mutex);
}

void fila_log_pop(FilaDeLogs *fila, char *msg_out) {
    pthread_mutex_lock(&fila->mutex);
    while (fila->contador == 0)
        pthread_cond_wait(&fila->nao_vazia, &fila->mutex);

    strncpy(msg_out, fila->buffer[fila->out], TAMANHO_MSG_LOG);
    fila->out = (fila->out + 1) % TAMANHO_FILA_LOG;
    fila->contador--;

    pthread_cond_signal(&fila->nao_cheia);
    pthread_mutex_unlock(&fila->mutex);
}

void fila_log_destroy(FilaDeLogs *fila) {
    pthread_mutex_destroy(&fila->mutex);
    pthread_cond_destroy(&fila->nao_vazia);
    pthread_cond_destroy(&fila->nao_cheia);
}