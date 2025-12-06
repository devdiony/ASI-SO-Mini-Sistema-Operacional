CC=gcc
CFLAGS=-g -Wall -pthread -I.
TARGET=asi_so

# Lista EXATA dos 5 arquivos .c que vamos usar
SRCS=main.c config.c ipc.c tarefas.c interface.c
OBJS=$(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJS) *.log *.exe