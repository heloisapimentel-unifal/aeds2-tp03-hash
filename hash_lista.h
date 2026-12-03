/* ==========================================================================
 * DCE792 Algoritmos e Estruturas de Dados II, UNIFAL MG
 * Trabalho Prático 3, avaliação de tabelas hash
 *
 * 1. Tabela hash com tratamento de colisões por listas encadeadas
 *
 * Felipe de Godoi Corrêa (2021.1.08.049)
 * Heloisa Pimentel de Souza (2022.1.08.008)
 * ========================================================================== */

#ifndef _H_HASH_LISTA_
#define _H_HASH_LISTA_

#include "jogador.h"

// Nó da lista encadeada de uma posição da tabela
struct no_lista {
	struct jogador dado;
	struct no_lista* proximo;
};

// Cada posição da tabela aponta para o início de uma lista
struct hash_lista {
	struct no_lista* posicoes[M];
};

/* Cria uma tabela com todas as listas vazias */
struct hash_lista* hl_criar(void);

/* Libera todos os nós e a tabela */
void hl_destruir(struct hash_lista* hash);

/* Insere o jogador no início da lista da sua posição. Retorna 1 se deu certo */
int hl_inserir(struct hash_lista* hash, struct jogador j);

/* Busca um jogador pelo nome. Retorna NULL se não encontrar */
struct jogador* hl_buscar(struct hash_lista* hash, const char* nome);

/* Remove um jogador pelo nome. Retorna 1 se removeu, 0 se não encontrou */
int hl_remover(struct hash_lista* hash, const char* nome);

#endif // _H_HASH_LISTA_
