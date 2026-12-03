/* ==========================================================================
 * DCE792 Algoritmos e Estruturas de Dados II, UNIFAL MG
 * Trabalho Prático 3, avaliação de tabelas hash
 *
 * Lê o jogadores.csv, insere todos os jogadores na tabela hash escolhida
 * (M = 1200, chave = nome completo) e imprime, numa única linha, o tempo
 * da inserção em milissegundos.
 *
 * Uso   ./tp03 <arquivo.csv> <algoritmo>
 *   1   tabela hash com listas encadeadas
 *   2   tabela hash com árvores balanceadas (AVL)
 *   3   tabela hash com endereçamento aberto
 *
 * Felipe de Godoi Corrêa (2021.1.08.049)
 * Heloisa Pimentel de Souza (2022.1.08.008)
 * ========================================================================== */

// Necessário para usar clock_gettime com -std=c99
#define _POSIX_C_SOURCE 199309L

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "jogador.h"
#include "hash_lista.h"
#include "hash_avl.h"
#include "hash_aberto.h"

#define MAX_JOGADORES 2000

// Lê o CSV (Nome,Posição,Naturalidade,Clube,Idade) e devolve quantos leu
int ler_jogadores(const char* caminho, struct jogador* jogadores, int max) {
	FILE* arquivo = fopen(caminho, "r");
	if (arquivo == NULL) {
		return -1;
	}

	char linha[512];
	int n = 0;

	// Pula o cabeçalho
	if (fgets(linha, sizeof(linha), arquivo) == NULL) {
		fclose(arquivo);
		return 0;
	}

	while (n < max && fgets(linha, sizeof(linha), arquivo) != NULL) {
		struct jogador* j = &jogadores[n];
		if (sscanf(linha, "%99[^,],%99[^,],%99[^,],%99[^,],%d",
		           j->nome, j->posicao, j->naturalidade, j->clube, &j->idade) == 5) {
			n++;
		}
	}

	fclose(arquivo);
	return n;
}

// Tempo atual em milissegundos (relógio monotônico, não sofre ajuste de hora)
double agora_ms(void) {
	struct timespec t;
	clock_gettime(CLOCK_MONOTONIC, &t);
	return t.tv_sec * 1e3 + t.tv_nsec / 1e6;
}

int main(int argc, char* argv[]) {
	if (argc != 3) {
		printf("Uso %s <arquivo.csv> <algoritmo>, sendo 1 lista, 2 AVL e 3 endereçamento aberto\n", argv[0]);
		return 1;
	}

	int algoritmo = atoi(argv[2]);
	if (algoritmo < 1 || algoritmo > 3) {
		printf("Algoritmo inválido, use 1, 2 ou 3\n");
		return 1;
	}

	struct jogador* jogadores = malloc(MAX_JOGADORES * sizeof(struct jogador));
	if (jogadores == NULL) {
		printf("Erro de memória\n");
		return 1;
	}

	int n = ler_jogadores(argv[1], jogadores, MAX_JOGADORES);
	if (n <= 0) {
		printf("Não foi possível ler %s\n", argv[1]);
		free(jogadores);
		return 1;
	}

	// A criação da tabela fica fora da medição, só a inserção é cronometrada
	double inicio, fim;
	int ok = 1;

	if (algoritmo == 1) {
		struct hash_lista* hash = hl_criar();
		inicio = agora_ms();
		for (int i = 0; i < n; i++) {
			ok = hl_inserir(hash, jogadores[i]) && ok;
		}
		fim = agora_ms();
		hl_destruir(hash);
	} else if (algoritmo == 2) {
		struct hash_avl* hash = ha_criar();
		inicio = agora_ms();
		for (int i = 0; i < n; i++) {
			ok = ha_inserir(hash, jogadores[i]) && ok;
		}
		fim = agora_ms();
		ha_destruir(hash);
	} else {
		struct hash_aberto* hash = hab_criar();
		inicio = agora_ms();
		for (int i = 0; i < n; i++) {
			ok = hab_inserir(hash, jogadores[i]) && ok;
		}
		fim = agora_ms();
		hab_destruir(hash);
	}

	free(jogadores);

	if (!ok) {
		printf("Erro ao inserir os jogadores\n");
		return 1;
	}

	// Saída em uma única linha com o tempo de inserção em ms
	printf("%.6f\n", fim - inicio);
	return 0;
}
