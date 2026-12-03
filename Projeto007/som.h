#ifndef SOM_H
#define SOM_H

#include <stdbool.h>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>

// para criar um som novo: 1) numero novo aqui, 2) aumentar TOTAL_SONS, 3) arquivo novo em iniciar_som
#define SOM_MOVER 0
#define SOM_CONFIRMAR 1
#define SOM_PULAR 2
#define SOM_GRANADA 3
#define SOM_DIARIO 4
#define SOM_COLETA 5
#define SOM_GAMEOVER 6
#define SOM_CONCLUSAO 7
#define SOM_GOLPE 8
#define SOM_ALERTA 9
#define SOM_PASSO 10
#define SOM_CORRIDA 11
#define TOTAL_SONS 12

#define VOLUME_MUSICA 0.15f
#define MUSICA_MENU 0
#define MUSICA_FASE1 1
#define MUSICA_FASE2 2
#define MUSICA_FASE3 3
#define TOTAL_MUSICAS 4

typedef struct Som {
    ALLEGRO_SAMPLE* efeitos[TOTAL_SONS];
    ALLEGRO_AUDIO_STREAM* musica_stream[TOTAL_MUSICAS];
    float ganho[TOTAL_SONS];
    float volume;
    bool ativo;
    float ganho_musica[TOTAL_MUSICAS];
    float musica_volume[TOTAL_MUSICAS];
    bool musica_no_inicio[TOTAL_MUSICAS];
} Som;

bool iniciar_som(Som* som);
void tocar_som(Som* som, int qual);
void atualizar_musica(Som* som, int faixa);

#endif // !som