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



int salvar(FILE *fptr){
	
	if (fopen_s(&fptr, "save.txt", "w") != 0) {
		return -1;
	}

	fclose(fptr);

	return 0;
}

int escrever(FILE* fptr) {
	if (fopen_s(&fptr, "save.txt", "w") != 0) {
		return -1;
	}

	fprintf(fptr, "Some text");

	fclose(fptr);

	return 0;
}
