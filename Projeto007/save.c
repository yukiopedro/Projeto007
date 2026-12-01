#pragma region libs e arquivos header

#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <string.h>
#include "personagem.h"
#include "cenario.h"
#include "menu.h"
#include "telas.h"
#include "mouse.h"
#include "som.h"
#include "pontuacao.h"
#include "relatorio.h"
#include "fases.h"
#include "ranking.h"
#include "granada.h"

#pragma endregion



/*
*		colinha para fopen_s :
*
*		"r"		Read an existing file
*		"w"		Write; create the file or erase its existing contents
*		"a"		Append; create the file if it does not exist
*		"r+"	Read and write an existing file
*		"w+"	Read and write; create or erase the file
*		"a+"	Read and append; create the file if needed
*/

int salvar(void){
	FILE* fptr = NULL;

	//fopen_s funciona basicamente como o 'fopen' mas ele tem alguns checks pra evitar erros de compilação mais grotescos...
	//Foi usado pois o fopen normal estava dando uns erros de null argument esquisitos.

	if (fopen_s(&fptr, "save.txt", "w") != 0) {
		return -1;
	}

	fclose(fptr);

	return 0;
}

int escrever(Partida* partida) {

	FILE* fptr = NULL;

	if (fopen_s(&fptr, "save.txt", "a") != 0) {
		return -1;
	}

	calcular_pontuacao(partida);

	fprintf(fptr,"%s\n%d", partida->nome, partida->pontuacao);

	fclose(fptr);

	return 0;
}

int ler(Partida* partida) {

	FILE* fptr = NULL;

	if (fopen_s(&fptr, "save.txt", "r") != 0) {
		return -1;
	}

	//fscanf(fptr, "save.txt", "r");

	fclose(fptr);

	return 0;
}


