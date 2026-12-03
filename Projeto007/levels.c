#include <stdio.h>
#include "levels.h"
#include <allegro5/allegro_primitives.h>

const Level LEVEL_1 = {
	{ //NPCs
		{1100, 650},
		{465, 370},
		{500, 10}
	},
	{ // plataformas
		{0, ALTURA_TELA-ALTURA_CHAO, LARGURA_TELA, ALTURA_CHAO},
		{0, -20, LARGURA_TELA, 20},
		{-20, 0, 20, ALTURA_TELA},
		{LARGURA_TELA, 0, 20, ALTURA_TELA},
		{210, 560, 230, 12},
		{465, 430, 470, 12},
		{800, 300, 130, 12},
		{0, 170, LARGURA_TELA, 12}
	},
	{ //coletáveis
		{1190, ALTURA_TELA - ALTURA_CHAO},
		{200, 170},
		{900, 300}

	},
	{ //saída
		1000, 170, 30, 50
	},
	{ //jogador
		50, 650
	}
};

const Level LEVEL_2 = {
	{ //NPCs
		{410, 180},
		{810, 180},
		{310, 350},
		{860, 350},
		{145, 480},
		{900, 480}
	},
	{ // plataformas
		{0, ALTURA_TELA - ALTURA_CHAO, LARGURA_TELA, ALTURA_CHAO},
		{0, -20, LARGURA_TELA, 20},
		{-20, 0, 20, ALTURA_TELA},
		{LARGURA_TELA, 0, 20, ALTURA_TELA},
		{410, 300, 200, 12},
		{310, 430, 300, 12},
		{145, 560, 565, 12},
		{710, 300, 200, 12},
		{710, 430, 300, 12},
		{710, 560, 465, 12},
		{LARGURA_TELA*3/4, 170, LARGURA_TELA/4, 12}
	},
	{ //coletáveis
		{310, 430},
		{710, 560},
		{710, 300}
	},
	{ //saída
		1100, 170, 30, 50
	},
	{ //jogador
		1100, 650
	}
};

const Level LEVEL_3 = {
	{ //NPCs
		{210, 510},
		{550, 300},
		{450, 250},
		{800, 250}
	},
	{ // plataformas
		{0, ALTURA_TELA - ALTURA_CHAO, LARGURA_TELA, ALTURA_CHAO},
		{0, -20, LARGURA_TELA, 20},
		{-20, 0, 20, ALTURA_TELA},
		{LARGURA_TELA, 0, 20, ALTURA_TELA},
		{210, 560, 50, 12},
		{365, 430, 50, 12},
		{450, 300, 50, 12},
		{300, 200, 50, 12},
		{550, 430, 50, 12},
		{800, 300, 50, 12},
		{0, 70, LARGURA_TELA, 12}
	},
	{ //coletáveis
		{300,200},
		{550, 430},
		{800, 300}
	},
	{ //saída
		1000, 70, 30, 50
	},
	{ //jogador
		1100, 50
	}
};

const Level* LEVELS[] = { &LEVEL_1, &LEVEL_2, &LEVEL_3 };

bool vet_vazio(float vet[], int tam) {
	for (int i = 0; i < tam; i++) {
		if (vet[i]) return false;
	}
	return true;
}

//inicializa os elementos da fase
void carregar_level(Level* lvl, NPC npcs[], int* total_npc, Cenario plataformas[], int* total_plat, Cenario coletaveis[], Cenario* saida, Personagem* player) {
	*total_npc = MAX_NPC;
	*total_plat = MAX_PLATAFORMAS;
	for (int i = 0; i < MAX_NPC; i++) {
		if (vet_vazio(lvl->npcs[i], 2)) {
			*total_npc = i+1;
			break;
		}
		criar_npc(npcs + i, lvl->npcs[i][0], lvl->npcs[i][1], GUARDA);
	}
	for (int i = 0; i < MAX_PLATAFORMAS; i++) {
		if (vet_vazio(lvl->plataformas[i], 4)) {
			*total_plat = i+1;
			break;
		}
		add_plataforma(plataformas+i, lvl->plataformas[i][0], lvl->plataformas[i][1], lvl->plataformas[i][2], lvl->plataformas[i][3]);
	}

	reiniciar_coletaveis();
	for (int i = 0; i < TOTAL_DOCUMENTOS_FASE; i++) {
		add_plataforma(coletaveis + i, lvl->coletaveis[i][0], lvl->coletaveis[i][1] - TAM_DOC, TAM_DOC, TAM_DOC);
	}

	for (int i = 0; i < TOTAL_DOCUMENTOS_FASE; i++) {
		add_plataforma(coletaveis+i, lvl->coletaveis[i][0], lvl->coletaveis[i][1] - TAM_DOC, TAM_DOC, TAM_DOC);
	}
	add_plataforma(saida, lvl->saida[0], lvl->saida[1] - lvl->saida[3], lvl->saida[2], lvl->saida[3]);
	criar_player(player, lvl->jogador[0], lvl->jogador[1]);
}

//renderiza os elementos da fase (o movimento do espião não está aqui)
void rodar_level(Personagem* spy, NPC guardas[], int npc_count, Cenario plataformas[], int cenario_count, Cenario coletaveis[], Cenario* saida, ALLEGRO_BITMAP* spritesheet, ALLEGRO_BITMAP* sprite_plat, ALLEGRO_BITMAP* sprite_doc, int frames, bool ativo) {
	for (int i = 0; i < npc_count; i++) {
		NPC* g = guardas + i;

		if (g->desmaiado > 0) {
			renderizar_estado(&(g->p), spritesheet, DESMAIADO);
			if (ativo) g->desmaiado--;
		}
		else {
			if (ativo) {
				mover_NPC(g);
				colisao_lanterna(spy, g);
			}

			if (g->alerta > 0) {
				renderizar_estado(&(g->p), spritesheet, ALERTA);
			}
			else {
				renderizar_personagem(&(g->p), spritesheet, ativo ? frames : 0);
			}
			renderizar_lanterna(g, spritesheet);
		}

		if (g->alerta > 0) {
			float cx = g->p.x + g->p.tam_x / 2;
			al_draw_filled_rectangle(cx - 2, g->p.y - 28, cx + 2, g->p.y - 14, al_map_rgb(255, 0, 0));
			al_draw_filled_rectangle(cx - 2, g->p.y - 10, cx + 2, g->p.y - 6, al_map_rgb(255, 0, 0));
			if (ativo) g->alerta--;
		}
	}
	spy->grounded = false;
	for (int i = 0; i < npc_count; i++) (guardas+i)->p.grounded = false;

	for (int i = 0; i < cenario_count; i++) {
		renderizar_plataformas(sprite_plat, plataformas + i);
		for (int j = 0; j < npc_count; j++) {
			
			colisao_plataforma(&(guardas + j)->p, (guardas + j)->p.y - (guardas + j)->p.vel_y, plataformas + i);
			colisao_cenario(guardas+j, plataformas+i);
			colisao_parede(guardas + j, plataformas + i);
		}
		colisao_plataforma(spy, spy->y - spy->vel_y, plataformas + i);
		colisao_cenario(spy, plataformas+i);
	}
	renderizar_documentos(sprite_doc, coletaveis);
	desenhar_saida(saida);
	chegou_saida(spy, saida);
}
