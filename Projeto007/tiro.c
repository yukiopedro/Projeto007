#include "tiro.h"

bool tiro_solicitado = false;
ALLEGRO_BITMAP* imagem_tiro = NULL;

void atirar(Tiro* tiro, const Personagem* spy) {

	if (tiro->used)
		return;


	tiro->x = spy->x + (spy->tam_x - TIRO_LARGURA) / 2.0f;
	tiro->y = spy->y + spy->tam_y /2.0f;
	tiro->dx = spy->sentido ? 10.0f : -10.0f;
	tiro->dy = -18.0f;
	tiro->frame = 0;
	tiro->used = true;
	tiro->colide = false;

}

void atualizar_tiro(Tiro* tiro, Cenario plataformas[], int total_plataformas) {

	if (!tiro->used)
		return;

	if (tiro->colide) {
		if (--tiro->frame)
			tiro->used = false;

		return;
	}

	float y_anterior = tiro->y;

	tiro->x += tiro->dx;
	tiro->y += tiro->dy;

	Personagem colisao = { 0 };
	colisao.x = tiro->x;
	colisao.y = tiro->y;
	colisao.tam_x = TIRO_LARGURA;
	colisao.tam_y = TIRO_ALTURA;
	colisao.vel_y = tiro->dy;

	for (int i = 0; i < total_plataformas && !colisao.grounded; i++)
		colisao_plataforma(&colisao, y_anterior, plataformas + i);

	if (colisao.grounded) {
		tiro->y = colisao.y;
		tiro->dy = 0;
		tiro->dx = 0;
		tiro->colide = true;
		tiro->frame = false;
	}
}

void desenhar_tiro(const Tiro* tiro)
{
		if (!tiro->used || !imagem_tiro)
			return;

		float alpha = tiro->colide
			? (float)tiro->frame / 30	//30fps
			: 1.0f;

		ALLEGRO_COLOR tint = al_map_rgba_f(1.0f, 1.0f, 1.0f, alpha);
		al_draw_tinted_scaled_bitmap(
			imagem_tiro,
			tint,
			0, 0,
			al_get_bitmap_width(imagem_tiro),
			al_get_bitmap_height(imagem_tiro),
			tiro->x, tiro->y,
			TIRO_LARGURA, TIRO_ALTURA,
			0
		);
	}

