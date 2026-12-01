#ifndef TIRO_H
#define TIRO_H

#include <stdbool.h>
#include <allegro5/allegro5.h>
#include "cenario.h"

typedef struct Tiro {
    float x, y, dx, dy;
    int frame;
    bool used;
    bool colide;
} Tiro;

#define TIRO_LARGURA 20.0f
#define TIRO_ALTURA 5.00f

extern bool tiro_solicitado;
extern ALLEGRO_BITMAP* imagem_tiro;

void atirar(Tiro* tiro, const Personagem* spy);
void atualizar_tiro(Tiro* tiro, Cenario plataformas[], int total_plataformas);
void desenhar_tiro(const Tiro* tiro);

#endif // !TIRO_H
