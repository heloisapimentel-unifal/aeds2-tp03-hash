/* ==========================================================================
 * DCE792 Algoritmos e Estruturas de Dados II, UNIFAL MG
 * Trabalho Prático 3, avaliação de tabelas hash
 *
 * 2. Tabela hash com tratamento de colisões por árvores AVL
 *
 * Felipe de Godoi Corrêa (2021.1.08.049)
 * Heloisa Pimentel de Souza (2022.1.08.008)
 * ========================================================================== */

#ifndef _H_HASH_AVL_
#define _H_HASH_AVL_

#include "jogador.h"

// Nó da árvore AVL, ordenada pelo nome do jogador
struct no_avl {
	struct jogador dado;
	struct no_avl* esquerda;
	struct no_avl* direita;
	int altura;
};

// Cada posição da tabela aponta para a raiz de uma árvore AVL
struct hash_avl {
	struct no_avl* posicoes[M];
};

/* Cria uma tabela com todas as árvores vazias */
struct hash_avl* ha_criar(void);

/* Libera todas as árvores e a tabela */
void ha_destruir(struct hash_avl* hash);

/* Insere o jogador na árvore da sua posição. Retorna 1 se deu certo */
int ha_inserir(struct hash_avl* hash, struct jogador j);

/* Busca um jogador pelo nome. Retorna NULL se não encontrar */
struct jogador* ha_buscar(struct hash_avl* hash, const char* nome);

/* Remove um jogador pelo nome. Retorna 1 se removeu, 0 se não encontrou */
int ha_remover(struct hash_avl* hash, const char* nome);

#endif // _H_HASH_AVL_
