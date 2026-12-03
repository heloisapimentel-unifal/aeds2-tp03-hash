/* ==========================================================================
 * DCE792 Algoritmos e Estruturas de Dados II, UNIFAL MG
 * Trabalho Prático 3, avaliação de tabelas hash
 *
 * 1. Tabela hash com tratamento de colisões por listas encadeadas
 * Jogadores com o mesmo valor de hash ficam na mesma lista. A inserção é
 * O(1) (entra no início da lista); busca e remoção custam O(1 + n/M) no
 * caso médio e O(n) no pior caso (todos na mesma lista).
 *
 * Felipe de Godoi Corrêa (2021.1.08.049)
 * Heloisa Pimentel de Souza (2022.1.08.008)
 * ========================================================================== */

#include <stdlib.h>
#include <string.h>
#include "hash_lista.h"

struct hash_lista* hl_criar(void) {
	struct hash_lista* hash = malloc(sizeof(struct hash_lista));
	if (hash == NULL) {
		return NULL;
	}
	for (int i = 0; i < M; i++) {
		hash->posicoes[i] = NULL;
	}
	return hash;
}

void hl_destruir(struct hash_lista* hash) {
	for (int i = 0; i < M; i++) {
		struct no_lista* atual = hash->posicoes[i];
		while (atual != NULL) {
			struct no_lista* proximo = atual->proximo;
			free(atual);
			atual = proximo;
		}
	}
	free(hash);
}

int hl_inserir(struct hash_lista* hash, struct jogador j) {
	struct no_lista* novo = malloc(sizeof(struct no_lista));
	if (novo == NULL) {
		return 0;
	}
	novo->dado = j;

	// Inserir no início evita percorrer a lista, custo O(1)
	int pos = hashing(j.nome);
	novo->proximo = hash->posicoes[pos];
	hash->posicoes[pos] = novo;
	return 1;
}

struct jogador* hl_buscar(struct hash_lista* hash, const char* nome) {
	struct no_lista* atual = hash->posicoes[hashing(nome)];
	while (atual != NULL) {
		if (strcmp(atual->dado.nome, nome) == 0) {
			return &atual->dado;
		}
		atual = atual->proximo;
	}
	return NULL;
}

int hl_remover(struct hash_lista* hash, const char* nome) {
	int pos = hashing(nome);
	struct no_lista* anterior = NULL;
	struct no_lista* atual = hash->posicoes[pos];

	while (atual != NULL && strcmp(atual->dado.nome, nome) != 0) {
		anterior = atual;
		atual = atual->proximo;
	}
	if (atual == NULL) {
		return 0;
	}

	// Desliga o nó da lista. Se era o primeiro, a posição passa a apontar
	// para o seguinte; senão, o anterior pula o nó removido
	if (anterior == NULL) {
		hash->posicoes[pos] = atual->proximo;
	} else {
		anterior->proximo = atual->proximo;
	}
	free(atual);
	return 1;
}
