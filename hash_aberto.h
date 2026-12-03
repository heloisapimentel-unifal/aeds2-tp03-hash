/* ==========================================================================
 * DCE792 Algoritmos e Estruturas de Dados II, UNIFAL MG
 * Trabalho Prático 3, avaliação de tabelas hash
 *
 * 3. Tabela hash com endereçamento aberto (sondagem linear)
 *
 * Felipe de Godoi Corrêa (2021.1.08.049)
 * Heloisa Pimentel de Souza (2022.1.08.008)
 * ========================================================================== */

#ifndef _H_HASH_ABERTO_
#define _H_HASH_ABERTO_

#include "jogador.h"

// Estado de cada posição do vetor
#define VAZIA 0
#define OCUPADA 1
#define REMOVIDA 2   // "lápide", não pode virar VAZIA, senão quebra a busca

struct posicao_aberto {
	struct jogador dado;
	int estado;
};

// Os jogadores ficam guardados diretamente no vetor de M posições
struct hash_aberto {
	struct posicao_aberto posicoes[M];
	int quantidade;
};

/* Cria uma tabela com todas as posições vazias */
struct hash_aberto* hab_criar(void);

/* Libera a tabela */
void hab_destruir(struct hash_aberto* hash);

/* Insere o jogador. Retorna 0 se a tabela estiver cheia */
int hab_inserir(struct hash_aberto* hash, struct jogador j);

/* Busca um jogador pelo nome. Retorna NULL se não encontrar */
struct jogador* hab_buscar(struct hash_aberto* hash, const char* nome);

/* Remove um jogador pelo nome. Retorna 1 se removeu, 0 se não encontrou */
int hab_remover(struct hash_aberto* hash, const char* nome);

#endif // _H_HASH_ABERTO_
