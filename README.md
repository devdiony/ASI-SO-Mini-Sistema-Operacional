🚗 ASI-SO: Mini Sistema Operacional de Controle de Estacionamento

Visão Geral

O ASI-SO é um protótipo de sistema operacional em espaço de usuário desenvolvido em C. Ele simula o núcleo de controle de um estacionamento automatizado, gerenciando tarefas concorrentes de monitoramento (sensores), atuação (cancelas) e registro (logs).

🛠️ Tecnologias e Conceitos

Linguagem C: Implementação de baixo nível.

Pthreads: Gerenciamento de múltiplas threads (sensores, monitor, log).

Sincronização: Uso rigoroso de Mutex e Condition Variables para evitar Race Conditions.

IPC: Comunicação entre threads via Fila de Mensagens e Memória Compartilhada (Variáveis Globais).

📂 Estrutura de Arquivos

main.c: Núcleo. Inicializa o sistema e executa a Interface de Usuário.

tarefas.c: Lógica das threads (Sensores, Monitor, Log).

config.c: Leitura do arquivo de configuração config.txt.

ipc.c: Implementação da Fila de Logs segura.

interface.c: Funções de desenho do menu textual.

Makefile: Script para compilação automatizada.

🚀 Como Compilar e Executar

Pré-requisitos

Compilador GCC (MinGW no Windows ou nativo no Linux).

Make.

Passos

Abra o terminal na pasta do projeto.

Compile o projeto:

make


Execute o sistema:

./asi_so


🎮 Guia de Uso

Ao iniciar, o sistema exibirá o status atual do estacionamento. Utilize o teclado para enviar sinais aos sensores:

e + Enter: Aciona o Sensor de Entrada. (Diminui vaga, abre cancela).

s + Enter: Aciona o Sensor de Saída. (Aumenta vaga, abre cancela).

q + Enter: Encerra o sistema (Shutdown seguro das threads e liberação de memória).

Verifique o arquivo estacionamento.log gerado para ver o histórico detalhado de operações.

Disciplina: Sistemas Operacionais II