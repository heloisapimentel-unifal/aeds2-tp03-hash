/* ==========================================================================
 * DCE792 Algoritmos e Estruturas de Dados II, UNIFAL MG
 * Trabalho Prático 3, avaliação de tabelas hash
 *
 * Felipe de Godoi Corrêa (2021.1.08.049)
 * Heloisa Pimentel de Souza (2022.1.08.008)
 * ========================================================================== */

#ifndef _H_JOGADOR_
#define _H_JOGADOR_

#define TAM_TEXTO 100

// Tamanho de todas as tabelas hash, definido no enunciado
#define M 1200

// Um jogador do jogadores.csv. A chave da hash é o nome completo.
struct jogador {
	char nome[TAM_TEXTO];
	char posicao[TAM_TEXTO];
	char naturalidade[TAM_TEXTO];
	char clube[TAM_TEXTO];
	int idade;
};

/* Função de hashing usada pelas três tabelas.
 * Método polinomial (regra de Horner) sobre os bytes do nome,
 * h = (h * 31 + c) mod M, para cada caractere c. */
int hashing(const char* chave);

#endif // _H_JOGADOR_
