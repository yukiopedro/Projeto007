#include <stdio.h>
#include "som.h"

bool iniciar_som(Som* som) { // liga o áudio e carrega todos os efeitos da lista
    const char* arquivos[TOTAL_SONS] = {
        "assets/mover.wav",
        "assets/confirmar.wav",
        "assets/pulo.wav",
        "assets/jogar_granada.wav",
        "assets/diario.wav",
        "assets/coletar.wav",
        "assets/gameover.wav",
        "assets/gg.wav",
        "assets/golpe.wav",
        "assets/alerta.wav",
        "assets/passo.wav",
        "assets/corrida.wav",
    };

    const char* arquivos_musica[TOTAL_MUSICAS] = {
    "assets/musica_menu.ogg",
    "assets/musica_fase1.ogg",
    "assets/musica_fase2.ogg",
    "assets/musica_fase3.ogg",
    };

    som->volume = 1.0f;
    som->ativo = false;

    for (int i = 0; i < TOTAL_SONS; i++) {
        som->ganho[i] = 1.0f;
    }
    
    som->ganho[SOM_PASSO] = 0.2f;
    som->ganho[SOM_CORRIDA] = 0.4f;
    som->ganho[SOM_ALERTA] = 0.5f;
    som->ganho[SOM_GRANADA] = 0.3f;
    som->ganho[SOM_PULAR] = 0.2f;
    som->ganho[SOM_CONCLUSAO] = 0.1f;

    for (int i = 0; i < TOTAL_SONS; i++) {
        som->efeitos[i] = NULL;
    }

    al_install_audio();
    al_init_acodec_addon();
    al_reserve_samples(8);

    for (int i = 0; i < TOTAL_MUSICAS; i++) {
        som->ganho_musica[i] = 0.0f;
        som->musica_volume[i] = VOLUME_MUSICA;
        som->musica_no_inicio[i] = true;

        som->musica_stream[i] = al_load_audio_stream(arquivos_musica[i], 4, 2048);
        if (som->musica_stream[i]) {
            al_attach_audio_stream_to_mixer(som->musica_stream[i], al_get_default_mixer());
            al_set_audio_stream_playmode(som->musica_stream[i], ALLEGRO_PLAYMODE_LOOP);
            al_set_audio_stream_gain(som->musica_stream[i], 0.0f);
            al_set_audio_stream_playing(som->musica_stream[i], i == MUSICA_MENU);
        }
    }

    for (int i = 0; i < TOTAL_SONS; i++) {
        som->efeitos[i] = al_load_sample(arquivos[i]);
    }

    som->ativo = true;
    return true;
}

void tocar_som(Som* som, int qual) { // toca o efeito pedido
    if (som == NULL || !som->ativo) {
        return;
    }
    if (qual < 0 || qual >= TOTAL_SONS || som->efeitos[qual] == NULL) {
        return;
    }

    al_play_sample(som->efeitos[qual], som->volume * som->ganho[qual], 0.0f, 1.0f, ALLEGRO_PLAYMODE_ONCE, NULL);
}

void atualizar_musica(Som* som, int faixa) { // faixa = qual música deve tocar. faz fade entre elas
    if (som == NULL || !som->ativo) {
        return;
    }

    for (int i = 0; i < TOTAL_MUSICAS; i++) {
        ALLEGRO_AUDIO_STREAM* s = som->musica_stream[i];
        if (s == NULL) {
            continue;
        }

        float alvo = (i == faixa) ? som->musica_volume[i] : 0.0f;

        if (i != MUSICA_MENU && alvo > 0.0f && !al_get_audio_stream_playing(s)) {
            al_set_audio_stream_playing(s, true);
            som->musica_no_inicio[i] = false;
        }

        float passo = som->musica_volume[i] / 30.0f;
        if (som->ganho_musica[i] < alvo) {
            som->ganho_musica[i] += passo;
            if (som->ganho_musica[i] > alvo) som->ganho_musica[i] = alvo;
        }
        else if (som->ganho_musica[i] > alvo) {
            som->ganho_musica[i] -= passo;
            if (som->ganho_musica[i] < alvo) som->ganho_musica[i] = alvo;
        }
        al_set_audio_stream_gain(s, som->ganho_musica[i]);

        if (i != MUSICA_MENU && alvo == 0.0f && som->ganho_musica[i] == 0.0f) {
            if (al_get_audio_stream_playing(s)) {
                al_set_audio_stream_playing(s, false);
            }

            if (faixa != -1 && !som->musica_no_inicio[i]) {
                al_rewind_audio_stream(s);
                som->musica_no_inicio[i] = true;
            }
        }
    }
}