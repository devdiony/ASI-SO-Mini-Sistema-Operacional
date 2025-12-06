#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int ler_configuracao(Configuracao *config) {
    FILE *arquivo = fopen("config.txt", "r");
    if (arquivo == NULL) return -1;

    char linha[256], chave[256], valor_str[256];

    // Valores padrao
    config->total_vagas = 10;
    config->tempo_verificacao_ms = 1000;
    strcpy(config->arquivo_log, "estacionamento.log");

    while (fgets(linha, sizeof(linha), arquivo)) {
        if (linha[0] == '#' || linha[0] == '\n') continue;
        if (sscanf(linha, "%[^=]=%s", chave, valor_str) == 2) {
            if (strcmp(chave, "VAGAS_TOTAIS") == 0) config->total_vagas = atoi(valor_str);
            else if (strcmp(chave, "TEMPO_VERIFICACAO_SENSOR_MS") == 0) config->tempo_verificacao_ms = atoi(valor_str);
            else if (strcmp(chave, "ARQUIVO_LOG") == 0) {
                strncpy(config->arquivo_log, valor_str, sizeof(config->arquivo_log) - 1);
                config->arquivo_log[sizeof(config->arquivo_log) - 1] = '\0';
            }
        }
    }
    fclose(arquivo);
    return 0;
}