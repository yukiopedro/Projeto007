#ifndef CENARIO_H
#define CENARIO_H

#include "personagem.h"

#define MAX_PLATAFORMAS 30
#define ALCANCE_COLETA  20.0f
#define ALTURA_CHAO 30
#define ALTURA_TELA 720
#define LARGURA_TELA 1280
#define LOCAL_SPRITE_DOCUMENTO "assets/documento.png"
#define TOTAL_DOCUMENTOS_FASE 3
#define TAM_DOC 26
#define SPRITE_DOC 32
#define LOCAL_SPRITE_PLATAFORMA "assets/plataforma.png"
#define SPRITE_PLAT 16
#define LOCAL_SPRITE_FUNDO "assets/fundo.png"

typedef struct Cenario {
    float x;
    float y;
    float w;
    float h;
} Cenario;

void add_plataforma(Cenario *plataforma, float x, float y, float w, float h);
bool se_tocam(Personagem* a, Cenario* b);
bool colisao_cenario(Personagem* r, Cenario* p);
int coletar_cenario(Personagem jogador, Cenario coletaveis[]);
void renderizar_plataformas(ALLEGRO_BITMAP* sprite, Cenario* plataforma);
void colisao_plataforma(Personagem* jogador, float y_anterior, Cenario* plataforma);
void renderizar_documentos(ALLEGRO_BITMAP* sprite, Cenario coletaveis[]);
bool chegou_saida(Personagem* jogador, Cenario* saida);
void desenhar_saida(Cenario* saida);
void reiniciar_coletaveis(void);
void colisao_parede(NPC* npc, Cenario* plataforma);

#endif // !cenario