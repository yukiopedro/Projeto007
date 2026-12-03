#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "cenario.h"
#include "personagem.h"
#include "pontuacao.h"

bool coletados[TOTAL_DOCUMENTOS_FASE];

void add_plataforma(Cenario *plataforma, float x, float y, float w, float h) {
    plataforma->x = x;
    plataforma->y = y;
    plataforma->w = w;
    plataforma->h = h;
}

bool se_tocam(Personagem* a, Cenario* b) {
    if (a->x < b->x + b->w) {
        if (a->x + a->tam_x > b->x) {
            if (a->y < b->y + b->h) {
                if (a->y + a->tam_y > b->y) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool colisao_cenario(Personagem* r, Cenario* p) { // retorna true se o personagem bate em alguma plataforma (chão, teto e paredes)
    if (se_tocam(r, p))
        return true;
    return false;
}

int coletar_cenario(Personagem jogador, Cenario coletaveis[]) { // retorna o número do documento coletado
    Personagem alcance = jogador;
    alcance.x -= ALCANCE_COLETA;
    alcance.y -= ALCANCE_COLETA;
    alcance.tam_x += 2 * ALCANCE_COLETA;
    alcance.tam_y += 2 * ALCANCE_COLETA;

    for (int i = 0; i < TOTAL_DOCUMENTOS_FASE; i++) {
        if (!coletados[i] && se_tocam(&alcance, coletaveis+i)) {
            coletados[i] = true;
            return i;
        }
    }
    return -1;
}

void renderizar_plataformas(ALLEGRO_BITMAP* sprite, Cenario* plataforma) { // desenha o sprite da plataforma
        for (float py = 0; py < plataforma->h; py += SPRITE_PLAT) {
            for (float px = 0; px < plataforma->w; px += SPRITE_PLAT) {
                float larg = SPRITE_PLAT;
                float alt = SPRITE_PLAT;

                if (px + larg > plataforma->w) { 
                    larg = plataforma->w - px;
                }
                if (py + alt > plataforma->h) { 
                    alt = plataforma->h - py;
                }
                al_draw_bitmap_region(sprite, 0, 0, larg, alt, plataforma->x + px, plataforma->y + py, 0);
            }
        }
}

void renderizar_documentos(ALLEGRO_BITMAP* sprite, Cenario coletaveis[]) { // desenha o sprite do documento
    for (int i = 0; i < TOTAL_DOCUMENTOS_FASE; i++) {
        if (!coletados[i]) {
            al_draw_scaled_bitmap(sprite, 0, 0, SPRITE_DOC, SPRITE_DOC, coletaveis[i].x, coletaveis[i].y, coletaveis[i].w, coletaveis[i].h, 0);
        }
    }
}

void colisao_plataforma(Personagem* jogador, float y_anterior, Cenario* plataforma) {  
    //if (jogador->vel_y < 0)
      //  return;
    
    bool sobrepoe_plataforma =
        jogador->x < plataforma->x + plataforma->w &&
        jogador->x + jogador->tam_x > plataforma->x;

    bool cruzou_plataforma =
        y_anterior + jogador->tam_y <= plataforma->y &&
        jogador->y + jogador->tam_y >= plataforma->y;

    if (sobrepoe_plataforma && cruzou_plataforma) {
        jogador->y = plataforma->y - jogador->tam_y;
        jogador->vel_y = 0;
        jogador->grounded = true;
    }
}

bool chegou_saida(Personagem* jogador, Cenario* saida) { // retorna true se o jogador está encostado na porta de saída
    return se_tocam(jogador, saida);
}

void desenhar_saida(Cenario* saida) { // desenha a porta de saída
    ALLEGRO_COLOR vermelho = al_map_rgb(200, 30, 30);
    ALLEGRO_COLOR branco = al_map_rgb(255, 255, 255);

    al_draw_filled_rectangle(saida->x, saida->y, saida->x + saida->w, saida->y + saida->h, vermelho);
    al_draw_rectangle(saida->x, saida->y, saida->x + saida->w, saida->y + saida->h, branco, 2.0f);
}

void reiniciar_coletaveis(void) { // marca todos os documentos como não coletados
    for (int i = 0; i < TOTAL_DOCUMENTOS_FASE; i++) {
        coletados[i] = false;
    }
}
// Impede o guarda de cair
void colisao_parede(NPC* npc, Cenario* plataforma) {
    Cenario plat = *plataforma;
    plat.y -= 5;
    if (se_tocam(npc, &plat)) {
        if (npc->p.x + npc->p.tam_x + npc->p.vel_x > plataforma->x + plataforma->w || npc->p.x + npc->p.vel_x < plataforma->x) {
            npc->p.x -= npc->p.vel_x;
            npc->p.sentido = !npc->p.sentido;
        }
    }
}
