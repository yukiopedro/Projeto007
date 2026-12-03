#ifndef TIRO_H
#define TIRO_H

#include <stdbool.h>
#include <allegro5/allegro5.h>
#include "cenario.h"
#include "personagem.h"

typedef struct Tiro {
    float x, y, dx, dy;
    double cooldown_fim;
    int frame;
    bool used;
    bool colide;
    bool esquerda;
} Tiro;

#define TIRO_LARGURA 20.0f
#define TIRO_ALTURA 5.00f
#define TIRO_COOLDOWN_SEGUNDOS 5.0

extern bool tiro_solicitado;
extern ALLEGRO_BITMAP* imagem_tiro;

bool atirar(Tiro* tiro, const Personagem* spy);
void atualizar_tiro(Tiro* tiro, Cenario plataformas[], int total_plataformas);
void desenhar_tiro(const Tiro* tiro);
bool incapacitar (Tiro* tiro, NPC* guarda);
 
#endif // !TIRO_H
