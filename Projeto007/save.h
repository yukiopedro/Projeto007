#ifndef SAVE_H
#define SAVE_H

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

int salvar(void);
int escrever(Partida* partida);
int ler(Partida* partida);

#endif // !SAVE_H
