#include "granada.h"
#include <allegro5/allegro_primitives.h>

bool jogar_solicitado = false;
ALLEGRO_BITMAP* imagem_granada = NULL;

void jogar_granada(GRANADA* g, const Personagem* spy)
{
    if (g->used)
        return;

    g->x = spy->x + (spy->tam_x - GRANADA_LARGURA) / 2.0f;
    g->y = spy->y + spy->tam_y / 2.0f;
    g->dx = spy->sentido ? 10.0f : -10.0f;
    g->dy = -18.0f;
    g->frame = 0;
    g->used = true;
    g->chao = false;
    g->detonado = false;
}

void atualizar_granada(GRANADA* g, Cenario plataformas[], int total_plataformas)
{
    if (!g->used)
        return;

    if (g->chao) {
        if (--g->frame <= 0)
            g->used = false;
        return;
    }

    float y_anterior = g->y;

    g->dy += GRANADA_GRAVIDADE;
    g->x += g->dx;
    g->y += g->dy;

    Personagem colisao = { 0 };
    colisao.x = g->x;
    colisao.y = g->y;
    colisao.tam_x = GRANADA_LARGURA;
    colisao.tam_y = GRANADA_ALTURA;
    colisao.vel_y = g->dy;

    for (int i = 0; i < total_plataformas && !colisao.grounded; i++)
        colisao_plataforma(&colisao, y_anterior, plataformas + i);

    if (colisao.grounded) {
        g->y = colisao.y;
        g->dy = 0;
        g->dx = 0;
        g->chao = true;
        g->frame = GRANADA_FADE_TICKS;
    }
}

void desenhar_granada(const GRANADA* g)
{
    if (!g->used)
        return;

    if (g->detonado) {
        float progresso = 1.0f - (float)g->frame / GRANADA_FADE_TICKS;
        float raio = GRANADA_RAIO_EXPLOSAO * progresso;
        float alpha = 1.0f - progresso;
        ALLEGRO_COLOR cor = al_map_rgba_f(1.0f, 0.45f, 0.05f, alpha);
        al_draw_circle(
            g->x + GRANADA_LARGURA / 2.0f,
            g->y + GRANADA_ALTURA / 2.0f,
            raio,
            cor,
            4.0f
        );
    }

    if (!imagem_granada)
        return;

    float alpha = g->chao
        ? (float)g->frame / GRANADA_FADE_TICKS
        : 1.0f;

    ALLEGRO_COLOR tint = al_map_rgba_f(1.0f, 1.0f, 1.0f, alpha);
    al_draw_tinted_scaled_bitmap(
        imagem_granada,
        tint,
        0, 0,
        al_get_bitmap_width(imagem_granada),
        al_get_bitmap_height(imagem_granada),
        g->x, g->y,
        GRANADA_LARGURA, GRANADA_ALTURA,
        0
    );
}

int bang(GRANADA* g, NPC guardas[], int total_guardas)
{
    if (!g->used || !g->chao || g->detonado)
        return 0;

    g->detonado = true;
    float centro_x = g->x + GRANADA_LARGURA / 2.0f;
    float centro_y = g->y + GRANADA_ALTURA / 2.0f;
    float raio_quadrado = GRANADA_RAIO_EXPLOSAO * GRANADA_RAIO_EXPLOSAO;
    int atingidos = 0;

    for (int i = 0; i < total_guardas; i++) {
        NPC* guarda = guardas + i;
        if (guarda->desmaiado > 0)
            continue;

        float ponto_x = centro_x;
        float ponto_y = centro_y;
        if (ponto_x < guarda->p.x)
            ponto_x = guarda->p.x;
        else if (ponto_x > guarda->p.x + guarda->p.tam_x)
            ponto_x = guarda->p.x + guarda->p.tam_x;
        if (ponto_y < guarda->p.y)
            ponto_y = guarda->p.y;
        else if (ponto_y > guarda->p.y + guarda->p.tam_y)
            ponto_y = guarda->p.y + guarda->p.tam_y;

        float dx = centro_x - ponto_x;
        float dy = centro_y - ponto_y;
        if (dx * dx + dy * dy <= raio_quadrado) {
            guarda->desmaiado = TEMPO_DESMAIADO;
            atingidos++;
        }
    }

    return atingidos;
}