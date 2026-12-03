#pragma region libs e arquivos header

#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <string.h>
#include "personagem.h"
#include "cenario.h"
#include "menu.h"
#include "telas.h"
#include "mouse.h"
#include "som.h"
#include "pontuacao.h"
#include "relatorio.h"
#include "fases.h"
#include "ranking.h"
#include "granada.h"
#include "levels.h"
#include "tiro.h"

#pragma endregion


void check(bool test, const char* description)
{
    if (test) return;

    printf("couldn't initialize %s\n", description);
    exit(1);
}

bool colisao(int ax1, int ay1, int ax2, int ay2, int bx1, int by1, int bx2, int by2) {

    if (ax1 > bx2) return false;
    if (ax2 < bx1) return false;
    if (ay1 > by2) return false;
    if (ay2 < by1) return false;

    return true;

}
const Level* lvl_atual = &LEVEL_1;
Personagem spy;
Tiro tiro;

int npc_count = 0;
NPC guardas[MAX_NPC];

int cenario_count = 0;
Cenario plataformas[MAX_PLATAFORMAS];

Cenario coletaveis[TOTAL_DOCUMENTOS_FASE];
Cenario saida;


void reiniciar_jogo(Diario* diario, Partida* partida, GRANADA* granada) { // reinicia o jogo
    carregar_level(lvl_atual, guardas, &npc_count, plataformas, &cenario_count, coletaveis, &saida, &spy);
    reiniciar_diario(diario);
    reiniciar_partida(partida);
    granada->used = false;
    tiro.used = false;
}

int main()
{

    check(al_init(), "allegro");
    check(al_install_keyboard(), "keyboard");
    check(al_install_mouse(), "mouse");
    check(al_init_image_addon(), "image addon");

    ALLEGRO_TIMER* timer = al_create_timer(1.0 / 30.0);
    check(timer, "timer");

    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
    check(queue, "queue");

    al_set_new_display_option(ALLEGRO_SAMPLE_BUFFERS, 1, ALLEGRO_SUGGEST);
    al_set_new_display_option(ALLEGRO_SAMPLES, 8, ALLEGRO_SUGGEST);
    al_set_new_bitmap_flags(ALLEGRO_MIN_LINEAR | ALLEGRO_MAG_LINEAR);

    float disp_x = LARGURA_TELA;
    float disp_y = ALTURA_TELA;

    al_set_new_display_flags(ALLEGRO_FULLSCREEN_WINDOW);

    ALLEGRO_DISPLAY* disp = al_create_display(disp_x, disp_y);
    check(disp, "display");

    ALLEGRO_BITMAP* icone = al_load_bitmap("assets/icone.png");
    if (icone != NULL) {
        al_set_display_icon(disp, icone);
        al_destroy_bitmap(icone);
    }

    float largura_tela = al_get_display_width(disp);
    float altura_tela = al_get_display_height(disp);

    float escala = largura_tela / disp_x;
    if (altura_tela / disp_y < escala) {
        escala = altura_tela / disp_y;
    }
    float desloc_x = (largura_tela - disp_x * escala) / 2;
    float desloc_y = (altura_tela - disp_y * escala) / 2;

    ALLEGRO_TRANSFORM tela_cheia;
    al_identity_transform(&tela_cheia);
    al_scale_transform(&tela_cheia, escala, escala);
    al_translate_transform(&tela_cheia, desloc_x, desloc_y);
    al_use_transform(&tela_cheia);

    imagem_granada = al_load_bitmap("assets/granada.png");
    check(imagem_granada, "assets/granada.png");

    imagem_tiro = al_load_bitmap("assets/tiro.png");
    check(imagem_tiro, "assets/tiro.png");

    Menu menu;
    check(iniciar_menu(&menu), "menu");

    Som som;
    iniciar_som(&som);
    menu.som = &som;

    Diario diario;
    check(iniciar_diario(&diario, menu.fonte_titulo), "diario");

    Menu pausa;
    iniciar_pausa(&pausa, &menu);

    Menu gameover;
    iniciar_gameover(&gameover, &menu);

    Menu confirmacao;
    iniciar_confirmacao(&confirmacao, &menu);

    Partida partida;
    reiniciar_partida(&partida);

    Relatorio relatorio;
    iniciar_relatorio(&relatorio);

    Menu alternativas;
    iniciar_perguntas(&alternativas, &menu);
    reiniciar_relatorio(&relatorio, &alternativas);

    Fases fases;
    iniciar_fases(&fases, &menu, diario.contexto);

    Ranking ranking;
    iniciar_ranking(&ranking, &menu);
    carregar_ranking(&ranking);

    Mouse mouse;
    iniciar_mouse(&mouse);

    TelaTexto instrucoes;
    iniciar_instrucoes(&instrucoes);

    TelaTexto creditos;
    iniciar_creditos(&creditos);

    ALLEGRO_FONT* font = al_create_builtin_font();
    check(font, "font");

    GRANADA granada = { 0 };
    
    check(al_init_primitives_addon(), "primitives");

    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_display_event_source(disp));
    al_register_event_source(queue, al_get_timer_event_source(timer));
    al_register_event_source(queue, al_get_mouse_event_source());

    bool done = false;
    bool redraw = true;
    bool rodando = true;
    int total_frames = 0;
    int alerta_guarda = 0;
    int faixa_musica = MUSICA_MENU;
    int tela = TELA_MENU;

    ALLEGRO_EVENT event;

    al_set_new_bitmap_flags(ALLEGRO_CONVERT_BITMAP);
    ALLEGRO_BITMAP* spritesheet = al_load_bitmap(LOCAL_SPRITESHEET);
    al_set_new_bitmap_flags(ALLEGRO_MIN_LINEAR | ALLEGRO_MAG_LINEAR);
    ALLEGRO_BITMAP* sprite_documento = al_load_bitmap(LOCAL_SPRITE_DOCUMENTO);
    ALLEGRO_BITMAP* sprite_plataforma = al_load_bitmap(LOCAL_SPRITE_PLATAFORMA);
    ALLEGRO_BITMAP* sprite_fundo = al_load_bitmap(LOCAL_SPRITE_FUNDO);

    ALLEGRO_COLOR branco = al_map_rgb(255, 255, 255);

#define KEY_SEEN     1
#define KEY_DOWN     2

    unsigned char key[ALLEGRO_KEY_MAX];
    memset(key, 0, sizeof(key));

    al_start_timer(timer);
    while (rodando)
    {
        al_wait_for_event(queue, &event);

        switch (event.type)
        {

        case ALLEGRO_EVENT_MOUSE_AXES:
            event.mouse.x = (event.mouse.x - desloc_x) / escala;
            event.mouse.y = (event.mouse.y - desloc_y) / escala;
            atualizar_mouse(&mouse, &event);
            break;
        case ALLEGRO_EVENT_MOUSE_BUTTON_DOWN:
            event.mouse.x = (event.mouse.x - desloc_x) / escala;
            event.mouse.y = (event.mouse.y - desloc_y) / escala;
            atualizar_mouse(&mouse, &event);
            break;

        case ALLEGRO_EVENT_TIMER:
            total_frames++;
            if (tela == TELA_JOGO || tela == TELA_PAUSA || tela == TELA_CONTROLES_PAUSA || tela == TELA_DIARIO) {
                faixa_musica = MUSICA_FASE1 + partida.fase;
            }
            else if (tela == TELA_GAMEOVER) {
                faixa_musica = -1;
            }
            else if (tela != TELA_CONFIRMA_SAIDA) {
                faixa_musica = MUSICA_MENU;
            }
            atualizar_musica(&som, faixa_musica);

            if (tela == TELA_FASES) {
                int acao = atualizar_fases(&fases, key, &mouse, disp_x);

                if (acao == ACAO_JOGAR) {
                    copiar_nome(partida.nome, fases.nome);
                    partida.fase = fases.atual;
                    lvl_atual = LEVELS[fases.atual];
                    diario.fase = fases.atual;
                    carregar_level(lvl_atual, guardas, &npc_count, plataformas, &cenario_count, coletaveis, &saida, &spy);
                    reiniciar_nome(&fases);
                    tela = TELA_JOGO;
				}
                if (acao == ACAO_VOLTAR_MENU) {
                    reiniciar_nome(&fases);
                    tela = TELA_MENU;
                }
                limpar_teclas(key);
                limpar_mouse(&mouse);
                redraw = true;
                break;
            }

            if (tela == TELA_RANKING) {
                int acao = atualizar_ranking(&ranking, key);

                if (acao == ACAO_VOLTAR_MENU) {
                    tela = TELA_MENU;
                }
                limpar_teclas(key);
                limpar_mouse(&mouse);
                redraw = true;
                break;
            }

            if (tela == TELA_RELATORIO) {
                bool fim_antes = relatorio.fim;
                int acao = atualizar_relatorio(&relatorio, &alternativas, &partida, key, &mouse, disp_x);

                if (!fim_antes && relatorio.fim) {
                    ordenar_ranking(&ranking, partida.fase, partida.nome, partida.pontuacao);
                    salvar_ranking(&ranking, partida.fase);
                }

                if (acao == ACAO_VOLTAR_MENU) {
                    ranking.fase_vista = partida.fase;
                    tela = TELA_RANKING;
                    reiniciar_jogo(&diario, &partida, &granada);
                }
                limpar_teclas(key);
                limpar_mouse(&mouse);
                redraw = true;
                break;
            }

            if (tela == TELA_CONFIRMA_SAIDA) {
                int acao = atualizar_confirmacao(&confirmacao, key, &mouse, disp_x);

                if (acao == ACAO_SIM) {
                    relatorio.fase = partida.fase;
                    reiniciar_relatorio(&relatorio, &alternativas);
                    tela = TELA_RELATORIO;
                }
                if (acao == ACAO_NAO) {
                    tela = TELA_JOGO;
                }
                limpar_teclas(key);
                limpar_mouse(&mouse);
                redraw = true;
                break;
            }

            if (tela != TELA_JOGO) {
                int tela_antes = tela;
                tela = atualizar_telas(tela, &menu, &pausa, &gameover, key, &mouse, disp_x, &done);

                if ((tela_antes == TELA_PAUSA && tela == TELA_MENU) || (tela_antes == TELA_GAMEOVER && tela != TELA_GAMEOVER)) {
                    reiniciar_jogo(&diario, &partida, &granada);
                }
                redraw = true;
                break;
            }

            partida.frames++;
            if (spy.grounded && (key[ALLEGRO_KEY_A] || key[ALLEGRO_KEY_D]) && !key[ALLEGRO_KEY_LCTRL]) {
                bool correndo = key[ALLEGRO_KEY_LSHIFT];
                int intervalo = correndo ? 8 : 14;
                if (partida.frames % intervalo == 0)
                    tocar_som(&som, correndo ? SOM_CORRIDA : SOM_PASSO);
            }
            bool estava_no_chao = spy.grounded;
            inputs_player(&spy, key);

            if (estava_no_chao && !spy.grounded) {
                tocar_som(&som, SOM_PULAR);
            }

            if (key[ALLEGRO_KEY_E]) {
                int documento = coletar_cenario(spy, coletaveis);

                if (documento != -1) {
                    coletar_documento(&diario, documento);
                    partida.documentos++;
                    tocar_som(&som, SOM_COLETA);
                }
                if (chegou_saida(&spy, &saida) && (key[ALLEGRO_KEY_E] & KEY_SEEN)) {
                    confirmacao.opcao = 1;
                    tela = TELA_CONFIRMA_SAIDA;
                }
            }

            if (key[ALLEGRO_KEY_F] & KEY_SEEN) {
                for (int g = 0; g < npc_count; g++) {
                    if (golpe(&spy, &guardas[g])) {
                        partida.guardas_fora++;
                        tocar_som(&som, SOM_GOLPE);
                        break;
                    }
                }
            }

            if (key[ALLEGRO_KEY_R] & KEY_SEEN) {
                for (int g = 0; g < npc_count; g++) {
                    if (incapacitar(&tiro, &guardas[g])) {
                        partida.guardas_fora++;
                        tocar_som(&som, SOM_GOLPE);
                        break;
                    }
                }
            }

            atualizar_aviso(&diario);

            if (key[ALLEGRO_KEY_P] & KEY_SEEN) {
                tocar_som(&som, SOM_DIARIO);
                tela = TELA_DIARIO;
            }

            if (key[ALLEGRO_KEY_K] & KEY_SEEN) { // TEMPORÁRIO
                relatorio.fase = partida.fase;
                reiniciar_relatorio(&relatorio, &alternativas);
                tela = TELA_RELATORIO;
            }

            if (jogar_solicitado) {
                bool tinha_granada = granada.used;
                jogar_granada(&granada, &spy);
                if (!tinha_granada && granada.used) {
                    tocar_som(&som, SOM_GRANADA);
                }
                jogar_solicitado = false;
            }
            atualizar_granada(&granada, plataformas, cenario_count);
            int guardas_atingidos = bang(&granada, guardas, npc_count);
            if (guardas_atingidos > 0) {
                partida.guardas_fora += guardas_atingidos;
                tocar_som(&som, SOM_GOLPE);
            }

            if (tiro_solicitado) {
                if (atirar(&tiro, &spy)) {
                    tocar_som(&som, SOM_GRANADA);
                }
                tiro_solicitado = false;
            }
            atualizar_tiro(&tiro, plataformas, cenario_count);
            for (int g = 0; g < npc_count; g++) {
                if (incapacitar(&tiro, &guardas[g])) {
                    partida.guardas_fora++;
                    tocar_som(&som, SOM_GOLPE);
                    break;
                }
            }

            if (key[ALLEGRO_KEY_ESCAPE] & KEY_SEEN) {
                pausa.opcao = 0;
                tela = TELA_PAUSA;
            }

            limpar_teclas(key);
            limpar_mouse(&mouse);
            redraw = true;
            break;

        case ALLEGRO_EVENT_KEY_DOWN:
            if (event.keyboard.keycode == ALLEGRO_KEY_Q && tela == TELA_JOGO &&
                !(key[ALLEGRO_KEY_Q] & KEY_DOWN)) {
                jogar_solicitado = true;
            }
            if (event.keyboard.keycode == ALLEGRO_KEY_R && tela == TELA_JOGO &&
                !(key[ALLEGRO_KEY_R] & KEY_DOWN)) {
                tiro_solicitado = true;
            }
            key[event.keyboard.keycode] = KEY_SEEN | KEY_DOWN;
            break;

        case ALLEGRO_EVENT_KEY_CHAR:
            if (tela == TELA_FASES) {
                digitar_nome(&fases, event.keyboard.unichar, event.keyboard.keycode);
            }
            break;

        case ALLEGRO_EVENT_KEY_UP:
            key[event.keyboard.keycode] &= ~KEY_DOWN;
            break;

        case ALLEGRO_EVENT_DISPLAY_CLOSE:
            done = true;
            break;
        }

        if (done)
            break;

        if (tela != TELA_JOGO && tela != TELA_PAUSA && tela != TELA_GAMEOVER && tela != TELA_CONFIRMA_SAIDA) {
            if (redraw && al_is_event_queue_empty(queue)) {
                if (tela == TELA_RELATORIO) {
                    desenhar_relatorio(&relatorio, &alternativas, &partida, disp_x, disp_y);
                }
                else if (tela == TELA_FASES) {
                    desenhar_fases(&fases, disp_x, disp_y);
                }
                else if (tela == TELA_RANKING) {
                    desenhar_ranking(&ranking, disp_x, disp_y);
                }
                else {
                    desenhar_telas(tela, &menu, &pausa, &instrucoes, &creditos, &diario, disp_x);
                }
                al_flip_display();
                redraw = false;
            }
            continue;
        }

        if (redraw && al_is_event_queue_empty(queue))
        {
            al_clear_to_color(al_map_rgb(0, 0, 0));
            al_draw_bitmap(sprite_fundo, 0, 0, 0);
            rodar_level(&spy, guardas, npc_count, plataformas, cenario_count, coletaveis, &saida, 
                        spritesheet, sprite_plataforma, sprite_documento, total_frames, tela == TELA_JOGO);
            desenhar_granada(&granada);
            desenhar_tiro(&tiro);
            renderizar_personagem(&spy, spritesheet, tela == TELA_JOGO ? total_frames : 0);

            int segundos = partida.frames / 30;
            al_draw_textf(menu.fonte_botao, branco, disp_x / 2, 10, ALLEGRO_ALIGN_CENTER, "%02d:%02d", segundos / 60, segundos % 60);
            desenhar_aviso(&diario, disp_x);
            
            if (tela == TELA_PAUSA) {
                desenhar_pausa(&pausa, disp_x, disp_y);
                al_flip_display();
                redraw = false;
                continue;
            }

            if (tela == TELA_GAMEOVER) {
                desenhar_gameover(&gameover, &partida, disp_x, disp_y);
                al_flip_display();
                redraw = false;
                continue;
            }

            if (tela == TELA_CONFIRMA_SAIDA) {
                desenhar_confirmacao(&confirmacao, disp_x, disp_y);
                al_flip_display();
                redraw = false;
                continue;
            }

            mover_player(&spy);

            if (spy.tam_x + spy.x >= disp_x) {
                spy.x = disp_x - spy.tam_x;
            }

            if (spy.x < 0) {
                spy.x = 0;
            }

            for (int g = 0; g < npc_count; g++) {
                if (ouvir_barulho(&spy, &guardas[g], key)) {
                    if (guardas[g].alerta == 0) {
                        tocar_som(&som, SOM_ALERTA);
                    }
                    guardas[g].alerta = 20;
                }
            }

            if (!spy.vivo) {
                calcular_pontuacao(&partida);
                tocar_som(&som, SOM_GAMEOVER);
                gameover.opcao = 0;
                tela = TELA_GAMEOVER;
            }

            if (granada.x + GRANADA_LARGURA >= disp_x) {
                granada.x = disp_x - GRANADA_LARGURA;
            }

            if (granada.x < 0)
                granada.x = 0;
                
            al_flip_display();

            redraw = false;
        }
    }

    al_destroy_bitmap(imagem_granada);
    al_destroy_font(font);
    al_destroy_display(disp);
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);

    return 0;
}