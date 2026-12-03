/* ==========================================================================
 * DCE792 Algoritmos e Estruturas de Dados II, UNIFAL MG
 * Trabalho Prático 3, avaliação de tabelas hash
 *
 * Felipe de Godoi Corrêa (2021.1.08.049)
 * Heloisa Pimentel de Souza (2022.1.08.008)
 * ========================================================================== */

#include "jogador.h"

int hashing(const char* chave) {
	unsigned long h = 0;
	// unsigned char para que letras acentuadas (UTF-8) não virem negativas
	for (const unsigned char* c = (const unsigned char*) chave; *c != '\0'; c++) {
		// O mod a cada passo evita estouro e não muda o resultado final
		h = (h * 31 + *c) % M;
	}
	return (int) h;
}
