/* ==========================================================================
 * DCE792 Algoritmos e Estruturas de Dados II, UNIFAL MG
 * Trabalho Prático 3, avaliação de tabelas hash
 *
 * 3. Tabela hash com endereçamento aberto (sondagem linear)
 * Não há estrutura auxiliar. Se a posição h(nome) está ocupada, tenta
 * h+1, h+2, ... (voltando ao início do vetor) até achar uma livre. O custo
 * cresce com o fator de carga n/M; com 1149 jogadores em 1200 posições a
 * tabela fica cerca de 96% cheia, o que gera longas sequências de sondagem.
 *
 * Felipe de Godoi Corrêa (2021.1.08.049)
 * Heloisa Pimentel de Souza (2022.1.08.008)
 * ========================================================================== */

#include <stdlib.h>
#include <string.h>
#include "hash_aberto.h"

struct hash_aberto* hab_criar(void) {
	struct hash_aberto* hash = malloc(sizeof(struct hash_aberto));
	if (hash == NULL) {
		return NULL;
	}
	for (int i = 0; i < M; i++) {
		hash->posicoes[i].estado = VAZIA;
	}
	hash->quantidade = 0;
	return hash;
}

void hab_destruir(struct hash_aberto* hash) {
	free(hash);
}

int hab_inserir(struct hash_aberto* hash, struct jogador j) {
	if (hash->quantidade == M) {
		return 0;
	}

	// Na sondagem linear, a primeira posição que não está OCUPADA serve
	// (posições REMOVIDA podem ser reaproveitadas)
	int pos = hashing(j.nome);
	while (hash->posicoes[pos].estado == OCUPADA) {
		pos = (pos + 1) % M;
	}
	hash->posicoes[pos].dado = j;
	hash->posicoes[pos].estado = OCUPADA;
	hash->quantidade++;
	return 1;
}

/* Devolve o índice do jogador no vetor, ou -1 se não estiver na tabela.
 * A busca só para numa posição VAZIA, pois uma REMOVIDA pode estar no meio do
 * caminho de um jogador inserido depois dela. */
static int hab_indice(struct hash_aberto* hash, const char* nome) {
	int pos = hashing(nome);
	for (int tentativas = 0; tentativas < M; tentativas++) {
		if (hash->posicoes[pos].estado == VAZIA) {
			return -1;
		}
		if (hash->posicoes[pos].estado == OCUPADA &&
		    strcmp(hash->posicoes[pos].dado.nome, nome) == 0) {
			return pos;
		}
		pos = (pos + 1) % M;
	}
	return -1;
}

struct jogador* hab_buscar(struct hash_aberto* hash, const char* nome) {
	int pos = hab_indice(hash, nome);
	return pos == -1 ? NULL : &hash->posicoes[pos].dado;
}

int hab_remover(struct hash_aberto* hash, const char* nome) {
	int pos = hab_indice(hash, nome);
	if (pos == -1) {
		return 0;
	}
	hash->posicoes[pos].estado = REMOVIDA;
	hash->quantidade--;
	return 1;
}
