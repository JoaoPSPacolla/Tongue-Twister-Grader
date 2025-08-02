#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#define MAX_FRASES 12

typedef struct frases {
	char trava_lingua[270];
	char* palavras[270];
	char* palavras_tratadas[270];
	int qtd_palavras;
	float dificuldade;
	char radical[270]; 
	char** substrings;
	int qtdRadical;
	int freqRadical;
} Frases;

// Converte uma letra para minúscula se for maiúscula
char converterMinusculo(char c) {
	if (c >= 'A' && c <= 'Z') {
		return c + 32;
	}
	return c;
}

// Remove acentos ASCII e converte tudo para minúsculas
char* removerAcentos(const char* palavra) {
	int len = strlen(palavra);
	char* nova = malloc(len + 1);
	int j = 0;
	for (int i = 0; palavra[i] != '\0'; i++) {
		unsigned char c = palavra[i];
		if (c != '-' && ispunct(c)) continue;
		if (c <= 127) {
			nova[j++] = converterMinusculo(c);
		}
	}
	nova[j] = '\0';
	return nova;
}

void bubbleSortFrases(Frases v[], int n) {
	for (int i = 0; i < n - 1; i++) {
		int mudou = 0;
		for (int j = 0; j < n - i - 1; j++) {
			if (v[j].dificuldade < v[j + 1].dificuldade) {
				Frases tmp = v[j];
				v[j] = v[j + 1];
				v[j + 1] = tmp;
				mudou = 1;
			}
		}
		if (!mudou) break;
	}
}

int main() {
	Frases f[MAX_FRASES];
	char string_digitada[270];
	char string_teste[270];
	int i = 0;

	do {
		fgets(string_digitada, 270, stdin);
		string_digitada[strcspn(string_digitada, "\n")] = '\0';
		string_digitada[strcspn(string_digitada, "\r")] = '\0';

		if (strcmp(string_digitada, "FIM") == 0) break;
		if (strlen(string_digitada) == 0) continue;

		strcpy(string_teste, string_digitada);
		strcpy(f[i].trava_lingua, string_digitada);

		char* palavra_momento = strtok(string_teste, " ");
		int j = 0;
		while (palavra_momento != NULL) {
			f[i].palavras[j] = malloc(strlen(palavra_momento) + 1);
			strcpy(f[i].palavras[j], palavra_momento);
			f[i].palavras_tratadas[j] = removerAcentos(palavra_momento);
			j++;
			palavra_momento = strtok(NULL, " ");
		}
		f[i].qtd_palavras = j;
		i++;
		if (i >= MAX_FRASES) break;
	} while (1);

	// Gerar substrings
	for (int l = 0; l < i; l++) {
		int capacidade_inicial = 1000;
		f[l].substrings = malloc(sizeof(char*) * capacidade_inicial);
		int capacidade = capacidade_inicial;
		int indice_sub = 0;

		for (int w = 0; w < f[l].qtd_palavras; w++) {
			if (f[l].palavras_tratadas[w] != NULL) {
				int len = strlen(f[l].palavras_tratadas[w]);
				for (int tam = 3; tam <= len; tam++) {
					for (int start = 0; start <= len - tam; start++) {
						if (indice_sub >= capacidade) {
							capacidade *= 2;
							char** temp = realloc(f[l].substrings, sizeof(char*) * capacidade);
							if (temp == NULL) {
								exit(1);
							}
							f[l].substrings = temp;
						}
						f[l].substrings[indice_sub] = malloc(tam + 1);
						strncpy(f[l].substrings[indice_sub], &f[l].palavras_tratadas[w][start], tam);
						f[l].substrings[indice_sub][tam] = '\0';
						indice_sub++;
					}
				}
			}
		}
		f[l].qtdRadical = indice_sub;
	}

	// Encontrar radical mais repetido
	for (int l = 0; l < i; l++) {
		int maior_frequencia = 0;
		char radical_mais_repetido[270] = "";
		for (int s = 0; s < f[l].qtdRadical; s++) {
			int contador = 0;
			for (int w = 0; w < f[l].qtd_palavras; w++) {
				if (f[l].palavras_tratadas[w] != NULL) {
					char* ocorrencia = f[l].palavras_tratadas[w];
					while ((ocorrencia = strstr(ocorrencia, f[l].substrings[s])) != NULL) {
						contador++;
						ocorrencia++;
					}
				}
			}
			if (contador > maior_frequencia || (contador == maior_frequencia && strlen(f[l].substrings[s]) > strlen(radical_mais_repetido))) {
				maior_frequencia = contador;
				strcpy(radical_mais_repetido, f[l].substrings[s]);
			}
		}
		strcpy(f[l].radical, radical_mais_repetido);
		f[l].freqRadical = maior_frequencia;
	}

	// Cálculo da dificuldade com proteção contra divisão por zero
	for (int l = 0; l < i; l++) {
		if (f[l].qtd_palavras != 0)
			f[l].dificuldade = (float)(f[l].freqRadical * strlen(f[l].radical)) / f[l].qtd_palavras;
		else
			f[l].dificuldade = 0;
	}

	// Exibir resultados
	bubbleSortFrases(f, i);
	for (int l = 0; l < i; l++) {
		printf("%s\r\n", f[l].trava_lingua);
		printf("%s %d", f[l].radical, f[l].freqRadical);
		printf("\n");
		printf("%.2f", f[l].dificuldade);
		printf("\n");
	}

	// Liberação de memória
	for (int l = 0; l < i; l++) {
		for (int j = 0; j < f[l].qtdRadical; j++) {
			free(f[l].substrings[j]);
		}
		free(f[l].substrings);
		for (int j = 0; j < f[l].qtd_palavras; j++) {
			free(f[l].palavras[j]);
			free(f[l].palavras_tratadas[j]);
		}
	}

	// printf("\n");
	return 0;
}