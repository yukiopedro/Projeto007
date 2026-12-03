#ifndef GRANADA_H
#define GRANADA_H

#include <stdbool.h>
#include <allegro5/allegro5.h>
#include "cenario.h"

typedef struct GRANADA {
    float x, y, dx, dy;
    int frame;
    bool used;
    bool chao;
    bool detonado;
} GRANADA;

#define GRANADA_LARGURA 20.0f
#define GRANADA_ALTURA 20.0f
#define GRANADA_GRAVIDADE 1.0f
#define GRANADA_FADE_TICKS 30
#define GRANADA_RAIO_EXPLOSAO 100.0f

extern bool jogar_solicitado;
extern ALLEGRO_BITMAP* imagem_granada;

void jogar_granada(GRANADA* g, const Personagem* spy);
void atualizar_granada(GRANADA* g, Cenario plataformas[], int total_plataformas);
void desenhar_granada(const GRANADA* g);
int bang(GRANADA* g, NPC guardas[], int total_guardas);

#endif // !GRANADA_H
