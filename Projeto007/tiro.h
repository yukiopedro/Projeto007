#ifndef TIRO_H

#include <stdbool.h>
#include <allegro5/allegro5.h>
#include "personagem.h"

typedef struct Tiro {
    float x, y, dx, dy;
    int frame;
    bool used;
    bool chao;
} Tiro;

#define TIRO_LARGURA 20.0f
#define TIRO_ALTURA 5.00f

#endif // !TIRO_H
