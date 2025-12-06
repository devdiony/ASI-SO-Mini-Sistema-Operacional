#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <windows.h>
#include "config.h"
#include "ipc.h"
#include "tarefas.h"
#include "interface.h"

FilaDeLogs g_fila;
Configuracao g_conf;
EstadoEstacionamento g_est;

int main() {
    printf("--- Iniciando ASI-SO (Threads) ---\n");

    if (ler_configuracao(&g_conf) != 0) return 1;

    // Inicializacao
    fila_log_init(&g_fila);
    
    g_est.total_vagas = g_conf.total_vagas;
    g_est.vagas_livres = g_conf.total_vagas;
    g_est.cancela_entrada_aberta = 0;
    g_est.cancela_saida_aberta = 0;
    
    pthread_mutex_init(&g_est.mutex_estado, NULL);
    pthread_cond_init(&g_est.cond_sensor_entrada, NULL);
    pthread_cond_init(&g_est.cond_sensor_saida, NULL);

    // Argumentos
    ArgsTarefasControle args = { &g_conf, &g_fila, &g_est };
    ArgsTarefaLog args_log = { &g_conf, &g_fila };

    // Threads
    pthread_t t_log, t_mon, t_se, t_ss;
    pthread_create(&t_log, NULL, tarefa_log, &args_log);
    pthread_create(&t_mon, NULL, tarefa_monitor, &args);
    pthread_create(&t_se, NULL, tarefa_sensor_entrada, &args);
    pthread_create(&t_ss, NULL, tarefa_sensor_saida, &args);

    // Interface (bloqueia aqui)
    executar_interface(&g_est, &g_fila);

    // Encerramento
    printf("[Main] Encerrando...\n");
    fila_log_push(&g_fila, "SHUTDOWN");
    pthread_join(t_log, NULL);

    pthread_mutex_destroy(&g_est.mutex_estado);
    pthread_cond_destroy(&g_est.cond_sensor_entrada);
    pthread_cond_destroy(&g_est.cond_sensor_saida);
    fila_log_destroy(&g_fila);

    return 0;
}