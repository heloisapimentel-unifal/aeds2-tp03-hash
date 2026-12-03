# Automatizando o makefile

# Nome do projeto
PROJ_NAME=tp03

# Arquivos .c e .h da pasta principal (testes e experimentos ficam de fora)
C_SOURCE=$(wildcard *.c)
H_SOURCE=$(wildcard *.h)

# Arquivos objeto
OBJ=$(C_SOURCE:.c=.o)

# Módulos das tabelas, usados também pelos testes e pelos experimentos
MODULOS=jogador.c hash_lista.c hash_avl.c hash_aberto.c

# Compilador
CC=gcc

# Flags (opções) para o compilador
CC_FLAGS=-Wall      \
         -Wextra    \
         -pedantic  \
         -std=c99   \
         -g         \
         -O2

#########################
# Compilação e linkagem #
#########################
all: $(PROJ_NAME)

$(PROJ_NAME): $(OBJ)
	$(CC) -o $@ $^

# Todo .o depende de todos os .h, então mexer num header recompila tudo
%.o: %.c $(H_SOURCE)
	$(CC) -c -o $@ $< $(CC_FLAGS)

# Executa as três tabelas com o jogadores.csv
run: $(PROJ_NAME)
	./$(PROJ_NAME) jogadores.csv 1
	./$(PROJ_NAME) jogadores.csv 2
	./$(PROJ_NAME) jogadores.csv 3

# Compila e executa os testes de correção
teste: testes/teste.c $(MODULOS) $(H_SOURCE)
	$(CC) $(CC_FLAGS) -o testes/teste testes/teste.c $(MODULOS)
	./testes/teste jogadores.csv

# Compila e executa os experimentos do relatório (gera resultados.csv)
experimentos: experimentos/bench.c $(MODULOS) $(H_SOURCE)
	$(CC) $(CC_FLAGS) -o experimentos/bench experimentos/bench.c $(MODULOS) -lm
	./experimentos/bench jogadores.csv > experimentos/resultados.csv

# Remove os arquivos gerados na compilação (no Windows usa del)
ifeq ($(OS),Windows_NT)
clean:
	del /Q *.o $(PROJ_NAME).exe testes\teste.exe experimentos\bench.exe 2>nul
else
clean:
	rm -f *.o $(PROJ_NAME) testes/teste experimentos/bench *~
endif

.PHONY: all run teste experimentos clean
