/* ==========================================================================
 * DCE792 Algoritmos e Estruturas de Dados II, UNIFAL MG
 * Trabalho Prático 3, avaliação de tabelas hash
 *
 * Testes de correção das três tabelas hash. Para cada ordem de entrada
 * (original, ordenada por nome e embaralhada) o programa
 *   1. insere todos os jogadores e confere se cada um é encontrado
 *   2. confere as propriedades de todas as árvores AVL (ordem das chaves,
 *      alturas guardadas e fator de balanceamento de no máximo 1 em módulo)
 *   3. remove os jogadores um a um, conferindo depois de cada remoção que
 *      a quantidade de homônimos encontrados bate com a esperada e que as
 *      árvores continuam válidas
 *   4. confere que as tabelas terminam vazias
 * Também testa a remoção de um nome que não existe e o pior caso em que
 * todas as chaves caem na mesma posição.
 *
 * Felipe de Godoi Corrêa (2021.1.08.049)
 * Heloisa Pimentel de Souza (2022.1.08.008)
 * ========================================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../jogador.h"
#include "../hash_lista.h"
#include "../hash_avl.h"
#include "../hash_aberto.h"

#define MAX_JOGADORES 2000

static int falhas = 0;

#define CONFERE(condicao, mensagem) \
	do { if (!(condicao)) { falhas++; printf("FALHOU %s\n", mensagem); } } while (0)

int ler_jogadores(const char* caminho, struct jogador* jogadores, int max) {
	FILE* arquivo = fopen(caminho, "r");
	if (arquivo == NULL) {
		return -1;
	}
	char linha[512];
	int n = 0;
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

/* Confere uma árvore AVL e devolve sua altura real. Os nomes da subárvore
 * esquerda precisam ser menores ou iguais ao do nó e os da direita maiores
 * ou iguais. A igualdade vale dos dois lados porque um homônimo inserido à
 * direita pode passar para a esquerda depois de uma rotação. */
static int conferir_avl(struct no_avl* no, const char* menor, const char* maior, int* erros) {
	if (no == NULL) {
		return 0;
	}
	if (menor != NULL && strcmp(no->dado.nome, menor) < 0) (*erros)++;
	if (maior != NULL && strcmp(no->dado.nome, maior) > 0) (*erros)++;
	int e = conferir_avl(no->esquerda, menor, no->dado.nome, erros);
	int d = conferir_avl(no->direita, no->dado.nome, maior, erros);
	int h = 1 + (e > d ? e : d);
	if (no->altura != h) (*erros)++;
	if (e - d > 1 || d - e > 1) (*erros)++;
	return h;
}

static int conferir_tabela_avl(struct hash_avl* hash) {
	int erros = 0;
	for (int p = 0; p < M; p++) {
		conferir_avl(hash->posicoes[p], NULL, NULL, &erros);
		// Toda chave da árvore precisa ter o hash da posição
		struct no_avl* r = hash->posicoes[p];
		if (r != NULL && hashing(r->dado.nome) != p) erros++;
	}
	return erros;
}

/* Quantos jogadores com este nome ainda deveriam estar na tabela,
 * sabendo que v[0..removidos) já saíram */
static int esperados(struct jogador* v, int n, int removidos, const char* nome) {
	int k = 0;
	for (int i = removidos; i < n; i++) {
		if (strcmp(v[i].nome, nome) == 0) k++;
	}
	return k;
}

/* Conta quantas vezes um nome aparece em cada tabela, para conferir os homônimos */
static int contar_lista(struct hash_lista* h, const char* nome) {
	int k = 0;
	for (struct no_lista* x = h->posicoes[hashing(nome)]; x != NULL; x = x->proximo) {
		if (strcmp(x->dado.nome, nome) == 0) k++;
	}
	return k;
}

static int contar_avl_no(struct no_avl* no, const char* nome) {
	if (no == NULL) return 0;
	return (strcmp(no->dado.nome, nome) == 0) + contar_avl_no(no->esquerda, nome) +
	       contar_avl_no(no->direita, nome);
}

static int contar_aberto(struct hash_aberto* h, const char* nome) {
	int k = 0;
	for (int p = 0; p < M; p++) {
		if (h->posicoes[p].estado == OCUPADA && strcmp(h->posicoes[p].dado.nome, nome) == 0) k++;
	}
	return k;
}

static void testar(const char* cenario, struct jogador* v, int n) {
	char msg[200];
	struct hash_lista* hl = hl_criar();
	struct hash_avl* ha = ha_criar();
	struct hash_aberto* hab = hab_criar();

	for (int i = 0; i < n; i++) {
		CONFERE(hl_inserir(hl, v[i]), "inserção na lista");
		CONFERE(ha_inserir(ha, v[i]), "inserção na AVL");
		CONFERE(hab_inserir(hab, v[i]), "inserção no endereçamento aberto");
	}
	CONFERE(hab->quantidade == n, "quantidade no endereçamento aberto");

	for (int i = 0; i < n; i++) {
		struct jogador* a = hl_buscar(hl, v[i].nome);
		struct jogador* b = ha_buscar(ha, v[i].nome);
		struct jogador* c = hab_buscar(hab, v[i].nome);
		snprintf(msg, sizeof(msg), "%s busca de %s", cenario, v[i].nome);
		CONFERE(a && b && c && !strcmp(a->nome, v[i].nome) &&
		        !strcmp(b->nome, v[i].nome) && !strcmp(c->nome, v[i].nome), msg);
	}
	snprintf(msg, sizeof(msg), "%s propriedades da AVL após inserir", cenario);
	CONFERE(conferir_tabela_avl(ha) == 0, msg);

	CONFERE(!hl_remover(hl, "Nome Que Não Existe"), "remover ausente da lista");
	CONFERE(!ha_remover(ha, "Nome Que Não Existe"), "remover ausente da AVL");
	CONFERE(!hab_remover(hab, "Nome Que Não Existe"), "remover ausente do aberto");
	CONFERE(hl_buscar(hl, "Nome Que Não Existe") == NULL, "buscar ausente");

	for (int i = 0; i < n; i++) {
		snprintf(msg, sizeof(msg), "%s remoção de %s", cenario, v[i].nome);
		CONFERE(hl_remover(hl, v[i].nome) && ha_remover(ha, v[i].nome) &&
		        hab_remover(hab, v[i].nome), msg);

		int k = esperados(v, n, i + 1, v[i].nome);
		snprintf(msg, sizeof(msg), "%s homônimos de %s", cenario, v[i].nome);
		CONFERE(contar_lista(hl, v[i].nome) == k &&
		        contar_avl_no(ha->posicoes[hashing(v[i].nome)], v[i].nome) == k &&
		        contar_aberto(hab, v[i].nome) == k, msg);

		// Depois de cada remoção, todos os que restam ainda são achados
		if (i % 50 == 0 || i == n - 1) {
			for (int r = i + 1; r < n; r++) {
				snprintf(msg, sizeof(msg), "%s busca de %s após remoções", cenario, v[r].nome);
				CONFERE(hl_buscar(hl, v[r].nome) && ha_buscar(ha, v[r].nome) &&
				        hab_buscar(hab, v[r].nome), msg);
			}
			snprintf(msg, sizeof(msg), "%s propriedades da AVL após remover", cenario);
			CONFERE(conferir_tabela_avl(ha) == 0, msg);
		}
	}

	int sobrou = 0;
	for (int p = 0; p < M; p++) {
		if (hl->posicoes[p] != NULL || ha->posicoes[p] != NULL ||
		    hab->posicoes[p].estado == OCUPADA) sobrou++;
	}
	snprintf(msg, sizeof(msg), "%s tabelas vazias no final", cenario);
	CONFERE(sobrou == 0 && hab->quantidade == 0, msg);

	hl_destruir(hl);
	ha_destruir(ha);
	hab_destruir(hab);
	printf("%-12s %d jogadores testados\n", cenario, n);
}

static int compara_nome(const void* a, const void* b) {
	return strcmp(((const struct jogador*) a)->nome, ((const struct jogador*) b)->nome);
}

int main(int argc, char* argv[]) {
	const char* caminho = argc > 1 ? argv[1] : "jogadores.csv";
	struct jogador* original = malloc(MAX_JOGADORES * sizeof(struct jogador));
	struct jogador* v = malloc(MAX_JOGADORES * sizeof(struct jogador));
	if (original == NULL || v == NULL) {
		printf("Erro de memória\n");
		return 1;
	}
	int n = ler_jogadores(caminho, original, MAX_JOGADORES);
	if (n <= 0) {
		printf("Não foi possível ler %s\n", caminho);
		return 1;
	}

	memcpy(v, original, n * sizeof(struct jogador));
	testar("original", v, n);

	qsort(v, n, sizeof(struct jogador), compara_nome);
	testar("ordenado", v, n);

	srand(792);
	memcpy(v, original, n * sizeof(struct jogador));
	for (int i = n - 1; i > 0; i--) {
		int k = rand() % (i + 1);
		struct jogador t = v[i];
		v[i] = v[k];
		v[k] = t;
	}
	testar("embaralhado", v, n);

	// Pior caso: todas as chaves com hashing igual a 0
	int k = 0;
	for (long c = 0; k < n; c++) {
		struct jogador j = original[k];
		snprintf(j.nome, TAM_TEXTO, "Jogador %ld", c);
		if (hashing(j.nome) == 0) {
			v[k++] = j;
		}
	}
	testar("pior caso", v, n);

	free(original);
	free(v);
	if (falhas == 0) {
		printf("Todos os testes passaram\n");
		return 0;
	}
	printf("%d testes falharam\n", falhas);
	return 1;
}
