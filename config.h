#ifndef CONFIG_H
#define CONFIG_H

typedef struct {
    int total_vagas;
    int tempo_verificacao_ms;
    char arquivo_log[256];
} Configuracao;

int ler_configuracao(Configuracao *config);

#endif