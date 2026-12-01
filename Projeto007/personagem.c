#include <stdio.h>

#include "personagem.h"
#include "cenario.h"
#include <allegro5/allegro5.h>



void criar_player(Personagem* player, float x, float y) {
    Personagem novo_player = {x, y, 36, 36, 0, 0, SPY, false, true, true};
    *player = novo_player;
}
// Aceita os inputs
void inputs_player(Personagem* player, char key[]) {
    if (player->grounded)
        player->vel_x /= 1.5;
    else if (player->vel_y <= VEL_TERMINAL)
        player->vel_y += GRAVIDADE;

    if ((key[ALLEGRO_KEY_W] || key[ALLEGRO_KEY_SPACE]) && player->grounded) {
        player->grounded = false;
        player->vel_y = -50;
    }
    if (key[ALLEGRO_KEY_A]) {
        player->vel_x = VEL_PERSONAGENS * -1;
        player->sentido = 0;
    }
    if (key[ALLEGRO_KEY_D]) {
        player->vel_x = VEL_PERSONAGENS;
        player->sentido = 1;
    }
    if ((key[ALLEGRO_KEY_S] & KEY_SEEN) && player->grounded && player->y + player->tam_y < ALTURA_TELA - ALTURA_CHAO - 1) {
        player->y += 20;
        player->grounded = false;
    }
    if ((key[ALLEGRO_KEY_D] || key[ALLEGRO_KEY_A]) && key[ALLEGRO_KEY_LSHIFT])
        player->vel_x *= 2;
    if ((key[ALLEGRO_KEY_D] || key[ALLEGRO_KEY_A]) && key[ALLEGRO_KEY_LCTRL])
        player->vel_x *= 0.5;
}

void mover_player(Personagem* p) {
    p->x += p->vel_x;
    p->y += p->vel_y;
    if (p->grounded && p->vel_x != 0) p->vel_x -= p->vel_x / ATRITO;
}

void criar_npc(NPC* endereco, float x, float y, int tipo) {
    NPC novo_npc = { {x, y, 34, 34, 0, 0, tipo, false, true, true}, 0, 0, 120, 34, 0};
    alinhar_lanterna(&novo_npc);
    *endereco = novo_npc;
}

void alinhar_lanterna(NPC* npc) {
    npc->cone_x = npc->p.x + ((npc->p.sentido) * npc->p.tam_x) - (!(npc->p.sentido) * npc->cone_w);
    npc->cone_y = npc->p.y - npc->cone_h + npc->p.tam_y - 4;
}

// Move o NPC
void mover_NPC(NPC* npc) {
    if (!npc->p.grounded && npc->p.vel_y <= VEL_TERMINAL)
        npc->p.vel_y += GRAVIDADE;
    if (npc->p.grounded) {
        npc->p.vel_x = VEL_GUARDA * (npc->p.sentido ? 1 : -1);
    }

    npc->p.x += npc->p.vel_x;
    npc->p.y += npc->p.vel_y;
    npc->cone_x += npc->p.vel_x;
    npc->cone_y += npc->p.vel_y;
    alinhar_lanterna(npc);
    //TODO: trocar teste por uma fuñção de colisão com paredes, quando existir
    if (npc->p.x <= 0 || npc->p.x >= 1260-npc->p.tam_x) {
        npc->p.x -= npc->p.vel_x;
        npc->p.sentido = !npc->p.sentido;
    }
}

void colisao_lanterna(Personagem* player, NPC* inimigo) {
    float corta_ponta = 16;
    float corta_y = 8;

    float x1 = inimigo->cone_x;
    float x2 = inimigo->cone_x + inimigo->cone_w;
    if (inimigo->p.sentido) x2 -= corta_ponta;
    else x1 += corta_ponta;

    float y1 = inimigo->cone_y + corta_y;
    float y2 = inimigo->cone_y + inimigo->cone_h - corta_y;


    if (player->x + player->tam_x <= inimigo->cone_x) return; //borda esquerda
    if (player->x >= inimigo->cone_x + inimigo->cone_w) return; //borda direita
    if (player->y + player->tam_y <= inimigo->cone_y) return; // borda superior
    if (player->y >= inimigo->cone_y + inimigo->cone_h) return; // borda inferior
    player->vivo = false;
    
}

void renderizar_estado(Personagem* p, ALLEGRO_BITMAP* spritesheet, int estado) {
    int bandeira = 0;
    if (!p->sentido) bandeira = ALLEGRO_FLIP_HORIZONTAL; // virado para a esquerda

    al_draw_scaled_bitmap(
        spritesheet,
        estado * SPRITE_W, p->tipo * SPRITE_H, SPRITE_W, SPRITE_H,
        p->x, p->y, p->tam_x, p->tam_y,
        bandeira);
}

// Função que renderizam personagens
void renderizar_personagem(Personagem* p, ALLEGRO_BITMAP* spritesheet, int frame) {
    int estado = PARADO;
    float vel = p->vel_x;

    if (vel < 0) {
        vel = -vel;
    }

    if (p->tipo == GUARDA) {
        // o guarda so tem as poses de andar (e desmaiado/alerta, desenhadas a parte)
        if (frame % 30 < 15) estado = ANDANDO1;
        else estado = ANDANDO2;
    }
    else {
        if (p->vel_y != 0) {
            estado = PULANDO;
        }
        else if (vel > 0.1) {
            if (vel > 10) { // correndo (SHIFT)
                if (frame % 12 < 6) estado = CORRENDO1;
                else estado = CORRENDO2;
            }
            else if (vel <= 6) { // andando devagar (CTRL)
                estado = DEVAGAR;
            }
            else { // andando
                if (frame % 30 < 15) estado = ANDANDO1;
                else estado = ANDANDO2;
            }
        }
    }

    renderizar_estado(p, spritesheet, estado);
}
void renderizar_lanterna(NPC* n, ALLEGRO_BITMAP* spritesheet) {
    int bandeira = 0;
    if (!n->p.sentido) bandeira = ALLEGRO_FLIP_HORIZONTAL;

    al_draw_scaled_bitmap(
        spritesheet,
        0, LANTERNA * SPRITE_H, SPRITE_W * 2, SPRITE_H,
        n->cone_x, n->cone_y, n->cone_w, n->cone_h,
        bandeira);
}

bool ouvir_barulho(Personagem* player, NPC* guarda, unsigned char* key) { // se o jogador corre perto do guarda, ele vira para o barulho. devolve true se ouviu
    if (guarda->desmaiado > 0) {
        return false;
    }
    
    bool correndo = key[ALLEGRO_KEY_LSHIFT] && (key[ALLEGRO_KEY_A] || key[ALLEGRO_KEY_D]);

    float dist_x = player->x - guarda->p.x;
    float dist_y = player->y - guarda->p.y;

    if (dist_x < 0) {
        dist_x = -dist_x;
    }
    if (dist_y < 0) {
        dist_y = -dist_y;
    }

    if (correndo && dist_x < ALCANCE_BARULHO && dist_y < 40) { // perto e no mesmo andar
        guarda->p.sentido = player->x > guarda->p.x;
        return true;
    }
    return false;
}

bool golpe(Personagem* player, NPC* guarda) { // jogador perto do guarda, por trás: deixa ele desmaiado. devolve true se acertou
    if (guarda->desmaiado > 0) {
        return false;
    }

    float dist_x = player->x - guarda->p.x;
    float dist_y = player->y - guarda->p.y;

    if (dist_x < 0) {
        dist_x = -dist_x;
    }
    if (dist_y < 0) {
        dist_y = -dist_y;
    }

    bool por_tras = (guarda->p.sentido && player->x < guarda->p.x) || (!guarda->p.sentido && player->x > guarda->p.x);

    if (dist_x < ALCANCE_GOLPE && dist_y < 40 && por_tras) {
        guarda->desmaiado = TEMPO_DESMAIADO;
        return true;
    }
    return false;
}