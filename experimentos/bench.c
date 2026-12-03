/* ==========================================================================
 * DCE792 Algoritmos e Estruturas de Dados II, UNIFAL MG
 * Trabalho Prático 3, avaliação de tabelas hash
 *
 * Programa auxiliar usado só para gerar os dados do relatório. Mede o tempo
 * de inserção e de remoção das três tabelas em vários cenários, repetindo
 * cada medição REPETICOES vezes, e imprime tudo em formato CSV.
 *
 * Cenários
 *   ordem      ordem original do CSV, ordenado por nome e embaralhado
 *   carga      n = 25%, 50%, 75% e 100% dos jogadores (embaralhados)
 *   pior       1149 chaves artificiais que caem todas na mesma posição
 * Também imprime estatísticas de ocupação das tabelas.
 *
 * Felipe de Godoi Corrêa (2021.1.08.049)
 * Heloisa Pimentel de Souza (2022.1.08.008)
 * ========================================================================== */

// Necessário para usar clock_gettime com -std=c99
#define _POSIX_C_SOURCE 199309L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include "../jogador.h"
#include "../hash_lista.h"
#include "../hash_avl.h"
#include "../hash_aberto.h"

#define MAX_JOGADORES 2000
#define REPETICOES 1000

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

double agora_ms(void) {
	struct timespec t;
	clock_gettime(CLOCK_MONOTONIC, &t);
	return t.tv_sec * 1e3 + t.tv_nsec / 1e6;
}

int compara_nome(const void* a, const void* b) {
	return strcmp(((const struct jogador*) a)->nome, ((const struct jogador*) b)->nome);
}

void embaralhar(struct jogador* v, int n) {
	for (int i = n - 1; i > 0; i--) {
		int k = rand() % (i + 1);
		struct jogador t = v[i];
		v[i] = v[k];
		v[k] = t;
	}
}

/* Mede inserção e remoção de v[0..n) na tabela escolhida, REPETICOES vezes.
 * Guarda média e desvio padrão (em ms) de cada operação. */
void medir(int algoritmo, struct jogador* v, int n,
           double* med_ins, double* dp_ins, double* med_rem, double* dp_rem) {
	double s_ins = 0, s2_ins = 0, s_rem = 0, s2_rem = 0;
	int erros = 0;

	for (int r = 0; r < REPETICOES; r++) {
		double t0, t1, t2;
		if (algoritmo == 1) {
			struct hash_lista* h = hl_criar();
			t0 = agora_ms();
			for (int i = 0; i < n; i++) hl_inserir(h, v[i]);
			t1 = agora_ms();
			for (int i = 0; i < n; i++) erros += !hl_remover(h, v[i].nome);
			t2 = agora_ms();
			hl_destruir(h);
		} else if (algoritmo == 2) {
			struct hash_avl* h = ha_criar();
			t0 = agora_ms();
			for (int i = 0; i < n; i++) ha_inserir(h, v[i]);
			t1 = agora_ms();
			for (int i = 0; i < n; i++) erros += !ha_remover(h, v[i].nome);
			t2 = agora_ms();
			ha_destruir(h);
		} else {
			struct hash_aberto* h = hab_criar();
			t0 = agora_ms();
			for (int i = 0; i < n; i++) hab_inserir(h, v[i]);
			t1 = agora_ms();
			for (int i = 0; i < n; i++) erros += !hab_remover(h, v[i].nome);
			t2 = agora_ms();
			hab_destruir(h);
		}
		s_ins += t1 - t0;
		s2_ins += (t1 - t0) * (t1 - t0);
		s_rem += t2 - t1;
		s2_rem += (t2 - t1) * (t2 - t1);
	}
	if (erros > 0) {
		fprintf(stderr, "ERRO: %d remoções falharam\n", erros);
	}
	*med_ins = s_ins / REPETICOES;
	*dp_ins = sqrt(s2_ins / REPETICOES - (*med_ins) * (*med_ins));
	*med_rem = s_rem / REPETICOES;
	*dp_rem = sqrt(s2_rem / REPETICOES - (*med_rem) * (*med_rem));
}

void cenario(const char* nome, struct jogador* v, int n) {
	const char* nomes[] = {"", "lista", "avl", "aberto"};
	for (int a = 1; a <= 3; a++) {
		double mi, di, mr, dr;
		medir(a, v, n, &mi, &di, &mr, &dr);
		printf("%s,%d,%s,%.5f,%.5f,%.5f,%.5f\n", nome, n, nomes[a], mi, di, mr, dr);
		fflush(stdout);
	}
}

int altura_avl(struct no_avl* no) {
	return no == NULL ? 0 : no->altura;
}

/* Estatísticas de ocupação com a ordem original do CSV */
void estatisticas(struct jogador* v, int n) {
	struct hash_lista* hl = hl_criar();
	struct hash_avl* ha = ha_criar();
	struct hash_aberto* hab = hab_criar();
	for (int i = 0; i < n; i++) {
		hl_inserir(hl, v[i]);
		ha_inserir(ha, v[i]);
		hab_inserir(hab, v[i]);
	}

	int usadas = 0, maior_lista = 0, maior_altura = 0;
	int hist[16] = {0};
	for (int p = 0; p < M; p++) {
		int k = 0;
		for (struct no_lista* x = hl->posicoes[p]; x != NULL; x = x->proximo) k++;
		if (k > 0) usadas++;
		if (k > maior_lista) maior_lista = k;
		hist[k < 15 ? k : 15]++;
		if (altura_avl(ha->posicoes[p]) > maior_altura) maior_altura = altura_avl(ha->posicoes[p]);
	}

	// Sondagens na busca bem sucedida do endereçamento aberto
	long total_sondagens = 0;
	int maior_sondagem = 0;
	for (int i = 0; i < n; i++) {
		int pos = hashing(v[i].nome), s = 1;
		while (strcmp(hab->posicoes[pos].dado.nome, v[i].nome) != 0) {
			pos = (pos + 1) % M;
			s++;
		}
		total_sondagens += s;
		if (s > maior_sondagem) maior_sondagem = s;
	}
	// Maior sequência contínua de posições ocupadas (agrupamento primário)
	int maior_grupo = 0, grupo = 0;
	for (int p = 0; p < 2 * M; p++) {
		if (hab->posicoes[p % M].estado == OCUPADA) {
			grupo++;
			if (grupo > maior_grupo && grupo <= M) maior_grupo = grupo;
		} else {
			grupo = 0;
		}
	}

	printf("# n=%d M=%d fator_carga=%.4f\n", n, M, (double) n / M);
	printf("# posicoes_usadas_encadeamento=%d vazias=%d maior_lista=%d maior_altura_avl=%d\n",
	       usadas, M - usadas, maior_lista, maior_altura);
	printf("# histograma_tamanho_lista");
	for (int k = 0; k < 16; k++) printf(" %d:%d", k, hist[k]);
	printf("\n# sondagens_media=%.3f maior_sondagem=%d maior_grupo=%d\n",
	       (double) total_sondagens / n, maior_sondagem, maior_grupo);

	hl_destruir(hl);
	ha_destruir(ha);
	hab_destruir(hab);
}

int main(int argc, char* argv[]) {
	const char* caminho = argc > 1 ? argv[1] : "../jogadores.csv";
	struct jogador* original = malloc(MAX_JOGADORES * sizeof(struct jogador));
	struct jogador* v = malloc(MAX_JOGADORES * sizeof(struct jogador));
	int n = ler_jogadores(caminho, original, MAX_JOGADORES);
	if (n <= 0) {
		printf("Não foi possível ler %s\n", caminho);
		return 1;
	}
	srand(792);

	estatisticas(original, n);
	printf("cenario,n,tabela,insercao_media_ms,insercao_dp_ms,remocao_media_ms,remocao_dp_ms\n");

	// Ordem da entrada
	memcpy(v, original, n * sizeof(struct jogador));
	cenario("original", v, n);
	qsort(v, n, sizeof(struct jogador), compara_nome);
	cenario("ordenado", v, n);
	memcpy(v, original, n * sizeof(struct jogador));
	embaralhar(v, n);
	cenario("embaralhado", v, n);

	// Fator de carga (prefixos do vetor embaralhado)
	int tamanhos[] = {n / 4, n / 2, 3 * n / 4, n};
	for (int t = 0; t < 4; t++) {
		cenario("carga", v, tamanhos[t]);
	}

	// Pior caso: n chaves artificiais com hashing igual a 0
	int k = 0;
	for (long c = 0; k < n; c++) {
		struct jogador j = original[k];
		snprintf(j.nome, TAM_TEXTO, "Jogador %ld", c);
		if (hashing(j.nome) == 0) {
			v[k++] = j;
		}
	}
	cenario("pior", v, n);

	free(original);
	free(v);
	return 0;
}
