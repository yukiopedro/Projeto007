#include "tiro.h"

bool tiro_solicitado = false;
ALLEGRO_BITMAP* imagem_tiro = NULL;

bool atirar(Tiro* tiro, const Personagem* spy) {

	double agora = al_get_time();
	if (tiro->used || agora < tiro->cooldown_fim)
		return false;

	tiro->x = spy->sentido ? spy->x + spy->tam_x : spy->x - TIRO_LARGURA;
	tiro->y = spy->y + (spy->tam_y - TIRO_ALTURA) / 2.0f;
	tiro->dx = spy->sentido ? 10.0f : -10.0f;
	tiro->esquerda = !spy->sentido;
	tiro->dy = 0;
	tiro->frame = 0;
	tiro->used = true;
	tiro->colide = false;
	tiro->cooldown_fim = agora + TIRO_COOLDOWN_SEGUNDOS;
	return true;

}

void atualizar_tiro(Tiro* tiro, Cenario plataformas[], int total_plataformas) {

	if (!tiro->used)
		return;

	if (tiro->colide) {
		if (--tiro->frame <= 0) {
			tiro->used = false;
			tiro->colide = false;
		}

		return;
	}

	tiro->x += tiro->dx;
	tiro->y += tiro->dy;
	if (tiro->x + TIRO_LARGURA < 0 || tiro->x > LARGURA_TELA ||
		tiro->y + TIRO_ALTURA < 0 || tiro->y > ALTURA_TELA) {
		tiro->used = false;
		return;
	}

	Personagem colisao = { 0 };
	colisao.x = tiro->x;
	colisao.y = tiro->y;
	colisao.tam_x = TIRO_LARGURA;
	colisao.tam_y = TIRO_ALTURA;
	for (int i = 0; i < total_plataformas; i++) {
		if (!se_tocam(&colisao, plataformas+i))
			continue;

		tiro->dy = 0;
		tiro->dx = 0;
		tiro->colide = true;
		tiro->frame = 30;
		break;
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
			tiro->esquerda ? ALLEGRO_FLIP_HORIZONTAL : 0
		);
	}

bool incapacitar(Tiro* tiro, NPC* guarda) {
	if (!tiro->used || tiro->colide || guarda->desmaiado > 0) {
		return false;
	}

	bool sobrepoe = tiro->x < guarda->p.x + guarda->p.tam_x &&
		tiro->x + TIRO_LARGURA > guarda->p.x &&
		tiro->y < guarda->p.y + guarda->p.tam_y &&
		tiro->y + TIRO_ALTURA > guarda->p.y;
	if (!sobrepoe)
		return false;

	guarda->desmaiado = TEMPO_DESMAIADO;
	tiro->used = false;

	return true;
}

