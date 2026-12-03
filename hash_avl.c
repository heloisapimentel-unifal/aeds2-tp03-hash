/* ==========================================================================
 * DCE792 Algoritmos e Estruturas de Dados II, UNIFAL MG
 * Trabalho Prático 3, avaliação de tabelas hash
 *
 * 2. Tabela hash com tratamento de colisões por árvores AVL
 * Jogadores com o mesmo valor de hash ficam na mesma árvore AVL, ordenada
 * pelo nome (strcmp). Como a árvore é balanceada, inserção, busca e remoção
 * custam O(log k), onde k é o número de jogadores naquela posição. No pior
 * caso (todos na mesma posição) o custo é O(log n), e não O(n) como na lista.
 *
 * Na inserção, nomes repetidos (há alguns no CSV, como "Pedro") seguem para
 * a subárvore direita, então todos os jogadores da entrada são guardados.
 * Depois de uma rotação, um homônimo pode acabar à esquerda de outro, o que
 * não atrapalha a busca, pois ela para no primeiro nó com o nome procurado.
 *
 * Felipe de Godoi Corrêa (2021.1.08.049)
 * Heloisa Pimentel de Souza (2022.1.08.008)
 * ========================================================================== */

#include <stdlib.h>
#include <string.h>
#include "hash_avl.h"

/* --------------------------------------------------------------------------
 * Funções auxiliares da AVL
 * -------------------------------------------------------------------------- */

// Altura de uma árvore vazia é 0, de uma folha é 1
static int altura(struct no_avl* no) {
	return no == NULL ? 0 : no->altura;
}

static int maior(int a, int b) {
	return a > b ? a : b;
}

static void atualizar_altura(struct no_avl* no) {
	no->altura = 1 + maior(altura(no->esquerda), altura(no->direita));
}

// Fator de balanceamento: positivo = pende pra esquerda, negativo = pra direita.
// Na AVL ele precisa ficar entre -1 e 1 em todos os nós.
static int balanceamento(struct no_avl* no) {
	return no == NULL ? 0 : altura(no->esquerda) - altura(no->direita);
}

/* Rotação simples à direita (caso EE)
 *
 *         y               x
 *        / \             / \
 *       x   C    -->    A   y
 *      / \                 / \
 *     A   B               B   C
 */
static struct no_avl* rotacao_direita(struct no_avl* y) {
	struct no_avl* x = y->esquerda;
	struct no_avl* b = x->direita;

	x->direita = y;
	y->esquerda = b;

	// y ficou embaixo de x, então a altura de y é atualizada primeiro
	atualizar_altura(y);
	atualizar_altura(x);
	return x;
}

/* Rotação simples à esquerda (caso DD)
 *
 *       x                   y
 *      / \                 / \
 *     A   y      -->      x   C
 *        / \             / \
 *       B   C           A   B
 */
static struct no_avl* rotacao_esquerda(struct no_avl* x) {
	struct no_avl* y = x->direita;
	struct no_avl* b = y->esquerda;

	y->esquerda = x;
	x->direita = b;

	atualizar_altura(x);
	atualizar_altura(y);
	return y;
}

/* Depois de inserir ou remover, confere o fator de balanceamento do nó e
 * aplica a rotação adequada. São quatro casos
 *   EE (filho esquerdo pende à esquerda)  rotação simples à direita
 *   DD (filho direito pende à direita)    rotação simples à esquerda
 *   ED (filho esquerdo pende à direita)   rotação à esquerda no filho, depois à direita no nó
 *   DE (filho direito pende à esquerda)   rotação à direita no filho, depois à esquerda no nó
 * Olhar o fator do filho (e não a chave inserida) faz a mesma função servir
 * para a inserção e para a remoção. */
static struct no_avl* rebalancear(struct no_avl* no) {
	atualizar_altura(no);
	int fb = balanceamento(no);

	if (fb > 1) {
		// Pende para a esquerda
		if (balanceamento(no->esquerda) < 0) {
			// Caso ED, que vira um caso EE
			no->esquerda = rotacao_esquerda(no->esquerda);
		}
		return rotacao_direita(no);
	}
	if (fb < -1) {
		// Pende para a direita
		if (balanceamento(no->direita) > 0) {
			// Caso DE, que vira um caso DD
			no->direita = rotacao_direita(no->direita);
		}
		return rotacao_esquerda(no);
	}
	return no;
}

/* Insere recursivamente e rebalanceia na volta da recursão.
 * Retorna a nova raiz da subárvore. Em *ok fica 0 se faltar memória. */
static struct no_avl* avl_inserir(struct no_avl* no, struct jogador j, int* ok) {
	if (no == NULL) {
		struct no_avl* novo = malloc(sizeof(struct no_avl));
		if (novo == NULL) {
			*ok = 0;
			return NULL;
		}
		novo->dado = j;
		novo->esquerda = NULL;
		novo->direita = NULL;
		novo->altura = 1;
		return novo;
	}

	if (strcmp(j.nome, no->dado.nome) < 0) {
		no->esquerda = avl_inserir(no->esquerda, j, ok);
	} else {
		// Nomes iguais também vão para a direita
		no->direita = avl_inserir(no->direita, j, ok);
	}
	return rebalancear(no);
}

/* Tira o menor nó da subárvore (o mais à esquerda), copia seu jogador para
 * *saida e rebalanceia na volta. Remover pela posição, e não pelo nome,
 * garante que sai exatamente o sucessor mesmo havendo nomes repetidos. */
static struct no_avl* avl_remover_menor(struct no_avl* no, struct jogador* saida) {
	if (no->esquerda == NULL) {
		*saida = no->dado;
		struct no_avl* direita = no->direita;
		free(no);
		return direita;
	}
	no->esquerda = avl_remover_menor(no->esquerda, saida);
	return rebalancear(no);
}

/* Remove recursivamente e rebalanceia na volta da recursão.
 * Retorna a nova raiz da subárvore. Em *removido fica 1 se achou o nome. */
static struct no_avl* avl_remover(struct no_avl* no, const char* nome, int* removido) {
	if (no == NULL) {
		return NULL;
	}

	int cmp = strcmp(nome, no->dado.nome);
	if (cmp < 0) {
		no->esquerda = avl_remover(no->esquerda, nome, removido);
	} else if (cmp > 0) {
		no->direita = avl_remover(no->direita, nome, removido);
	} else {
		*removido = 1;

		if (no->esquerda == NULL || no->direita == NULL) {
			// Com zero ou um filho, o filho (ou NULL) toma o lugar do nó
			struct no_avl* filho = no->esquerda != NULL ? no->esquerda : no->direita;
			free(no);
			return filho;
		}

		// Com dois filhos, o sucessor (menor da subárvore direita) é tirado de
		// lá e copiado para este nó
		no->direita = avl_remover_menor(no->direita, &no->dado);
	}
	return rebalancear(no);
}

static void avl_destruir(struct no_avl* no) {
	if (no == NULL) {
		return;
	}
	avl_destruir(no->esquerda);
	avl_destruir(no->direita);
	free(no);
}

/* --------------------------------------------------------------------------
 * Funções da tabela hash
 * -------------------------------------------------------------------------- */

struct hash_avl* ha_criar(void) {
	struct hash_avl* hash = malloc(sizeof(struct hash_avl));
	if (hash == NULL) {
		return NULL;
	}
	for (int i = 0; i < M; i++) {
		hash->posicoes[i] = NULL;
	}
	return hash;
}

void ha_destruir(struct hash_avl* hash) {
	for (int i = 0; i < M; i++) {
		avl_destruir(hash->posicoes[i]);
	}
	free(hash);
}

int ha_inserir(struct hash_avl* hash, struct jogador j) {
	int ok = 1;
	int pos = hashing(j.nome);
	hash->posicoes[pos] = avl_inserir(hash->posicoes[pos], j, &ok);
	return ok;
}

struct jogador* ha_buscar(struct hash_avl* hash, const char* nome) {
	struct no_avl* atual = hash->posicoes[hashing(nome)];
	while (atual != NULL) {
		int cmp = strcmp(nome, atual->dado.nome);
		if (cmp == 0) {
			return &atual->dado;
		}
		atual = cmp < 0 ? atual->esquerda : atual->direita;
	}
	return NULL;
}

int ha_remover(struct hash_avl* hash, const char* nome) {
	int removido = 0;
	int pos = hashing(nome);
	hash->posicoes[pos] = avl_remover(hash->posicoes[pos], nome, &removido);
	return removido;
}
