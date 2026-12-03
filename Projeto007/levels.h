#ifndef LEVELS_H
#define LEVELS_H
#include <allegro5/allegro5.h>
#include "personagem.h"
#include "cenario.h"
#include "pontuacao.h"

#define MAX_NPC 20

typedef struct Level {
	float npcs[MAX_NPC][2]; // x e y dos npc
	float plataformas[MAX_PLATAFORMAS][4]; // x, y, altura e largura das plataformas
	float coletaveis[TOTAL_DOCUMENTOS_FASE][2]; //x e y dos coletáveis
	float saida[4];
	float jogador[2];
} Level;

extern const Level LEVEL_1;
extern const Level LEVEL_2;
extern const Level LEVEL_3;
extern const Level* LEVELS[3];

bool vet_vazio(float vet[], int tam);
void carregar_level(Level* lvl, NPC npcs[], int* total_npc, Cenario plataformas[], int* total_plat, Cenario coletaveis[], Cenario* saida, Personagem* player);
void rodar_level(Personagem* spy, NPC guardas[], int npc_count, Cenario plataformas[], int cenario_count, Cenario coletaveis[], Cenario* saida, ALLEGRO_BITMAP* spritesheet, ALLEGRO_BITMAP* sprite_plat, ALLEGRO_BITMAP* sprite_doc, int frames, bool ativo);

#endif // !LEVELS_H
