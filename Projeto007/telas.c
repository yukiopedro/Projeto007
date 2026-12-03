#include <stdlib.h>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
#include "telas.h"

void iniciar_tela_texto(TelaTexto* tela, const char* titulo) { // define o título e zera a quantidade de linhas
    tela->titulo = titulo;
    tela->total = 0;
}

void add_linha(TelaTexto* tela, const char* esquerda, const char* direita) { // acrescenta uma linha na esquerda e direita na tela de texto
    if (tela->total >= MAX_LINHAS) {
        return;
    }
    tela->esquerda[tela->total] = esquerda;
    tela->direita[tela->total] = direita;
    tela->total++;
}

void iniciar_instrucoes(TelaTexto* tela) { // preenche a tela de controles
    iniciar_tela_texto(tela, "CONTROLES");
    add_linha(tela, "A / D", "ANDAR");
    add_linha(tela, "W / ESPAÇO", "PULAR");
    add_linha(tela, "SHIFT", "CORRER");
    add_linha(tela, "CTRL", "ANDAR DEVAGAR");
    add_linha(tela, "F", "GOLPE PELAS COSTAS");
    add_linha(tela, "R", "ATIRAR");
    add_linha(tela, "E", "INTERAGIR");
    add_linha(tela, "Q", "JOGAR GRANADA");
    add_linha(tela, "P", "ABRIR DIÁRIO");
    add_linha(tela, "ESC", "PAUSAR");
}

void iniciar_creditos(TelaTexto* tela) { // preenche a tela de créditos
    iniciar_tela_texto(tela, "CRÉDITOS");
    add_linha(tela, "DAVI GERMANO", NULL);
    add_linha(tela, "PEDRO AUGUSTO", NULL);
    add_linha(tela, "PEDRO YUKIO", NULL);
    add_linha(tela, "", NULL);
    add_linha(tela, "COVERT AFFAIR - KEVIN MACLEOD (CC BY 4.0)", NULL);
    add_linha(tela, "INTRUDER 1/2 E ENCOUNTER - MGS (KONAMI)", NULL);
    add_linha(tela, "FONTE: PRESS START 2P - CODEMAN38 (OFL)", NULL);
    add_linha(tela, "", NULL);
    add_linha(tela, "FEITO EM C COM ALLEGRO 5", NULL);
}

void desenhar_tela_texto(TelaTexto* tela, ALLEGRO_FONT* fonte_titulo, ALLEGRO_FONT* fonte_texto, float disp_x) { // desenha título e linhas
    ALLEGRO_COLOR branco = al_map_rgb(255, 255, 255);
    ALLEGRO_COLOR vermelho = al_map_rgb(255, 0, 0);

    al_clear_to_color(al_map_rgb(0, 0, 0));

    al_draw_text(fonte_titulo, vermelho, disp_x / 2, 70, ALLEGRO_ALIGN_CENTER, tela->titulo);

    for (int i = 0; i < tela->total; i++) {
        float y = 200 + i * 38;

        if (tela->direita[i] == NULL) {
            al_draw_text(fonte_texto, branco, disp_x / 2, y, ALLEGRO_ALIGN_CENTER, tela->esquerda[i]);
        }
        else {
            al_draw_text(fonte_texto, vermelho, disp_x / 2 - 40, y, ALLEGRO_ALIGN_RIGHT, tela->esquerda[i]);
            al_draw_text(fonte_texto, branco, disp_x / 2 + 40, y, 0, tela->direita[i]);
        }
    }
    al_draw_text(fonte_texto, branco, disp_x / 2, 660, ALLEGRO_ALIGN_CENTER, "ESC PARA VOLTAR");
}

void limpar_teclas(unsigned char* key) { // apaga as teclas apertadas e mantém as teclas seguradas para cada aperto valer uma vez só
    for (int i = 0; i < ALLEGRO_KEY_MAX; i++) {
        if (key[i] == (KEY_SEEN | KEY_DOWN)) {
            key[i] = KEY_DOWN;
        }
        else if (key[i] == KEY_SEEN) {
            key[i] = 0;
        }
    }
}

bool iniciar_diario(Diario* diario, ALLEGRO_FONT* fonte_titulo) { // escreve os textos do diário e carrega a fonte
    diario->fonte_titulo = fonte_titulo;
    diario->fonte = al_load_ttf_font("assets/PressStart2P-Regular.ttf", 16, 0);
    diario->fonte_aviso = al_load_ttf_font("assets/PressStart2P-Regular.ttf", AVISO_FONTE, 0);
    diario->fase = 0;

    // fase 1
    diario->contexto[0] = "Estamos em 1957, em plena Guerra Fria. A União Soviética lançou o Sputnik, o primeiro satélite artificial da história, e os americanos olham para o céu com medo de estar ficando para trás na Corrida Espacial. Infiltrado na CIA, preciso encontrar os documentos que mostram o medo e os planos de Washington. Se me descobrirem, a missão e a minha vida acabam aqui.";

    diario->titulo[0][0] = "OUT 1957 - O FOGUETE R-7";
    diario->texto[0][0] = "O Sputnik foi lançado por um foguete R-7, que também pode levar uma bomba nuclear até os EUA. O satélite é um aviso ao mundo.";
    diario->titulo[0][1] = "04/10/1957 - SPUTNIK 1";
    diario->texto[0][1] = "A URSS lançou o primeiro satélite artificial da história. O bipe do Sputnik pode ser ouvido por rádio no mundo todo. Os americanos estão em choque.";
    diario->titulo[0][2] = "06/12/1957 - FALHA DO VANGUARD";
    diario->texto[0][2] = "O foguete americano Vanguard explodiu logo após decolar, diante das câmeras. Os jornais falam em fracasso. Os EUA correm para tentar de novo.";

    // fase 2
    diario->contexto[1] = "Outubro de 1962. O mundo está à beira de uma guerra nuclear: a URSS instalou mísseis em Cuba, a poucos quilômetros dos EUA, e Washington investiga a ilha. Infiltrado na inteligência americana, preciso descobrir o que a CIA sabe sobre nossas instalações antes que os documentos cheguem ao alto comando. Se descobrirem tudo, a crise sai do controle.";

    diario->titulo[1][0] = "15/10/1962 - DESCOBERTA DOS MÍSSEIS";
    diario->texto[1][0] = "Fotos de um avião espião U-2 revelam lançadores de mísseis soviéticos perto de San Cristóbal. Washington tem provas de nossa presença.";

    diario->titulo[1][1] = "19/10/1962 - AVALIAÇÃO DA AMEAÇA SOVIÉTICA";
    diario->texto[1][1] = "Confirmada a presença de mísseis SS-4 em Cuba, com pelo menos oito lançadores em duas áreas. Os americanos já conhecem parte de nossa capacidade.";

    diario->titulo[1][2] = "17/04/1961 - INVASÃO DA BAÍA DOS PORCOS";
    diario->texto[1][2] = "Exilados cubanos treinados pela CIA invadem Cuba para derrubar Fidel Castro, mas são derrotados. Washington aceita intervir na ilha.";

    // fase 3
    diario->contexto[2] = "Estamos em 1975, em plena Guerra Fria. A América do Sul vive sob ditaduras militares que veem qualquer oposição como ameaça. Infiltrado nos serviços secretos, preciso descobrir como funciona a rede chamada Operação Condor. Cada documento revela parte de um plano de perseguição além das fronteiras. Se descobrirem minha identidade, desapareço sem deixar rastros.";

    diario->titulo[2][0] = "25/11/1975 - REUNIÃO SECRETA";
    diario->texto[2][0] = "Os serviços secretos de Argentina, Bolívia, Chile, Paraguai e Uruguai se reúnem em Santiago, a convite da DINA, para criar uma rede contra opositores políticos.";

    diario->titulo[2][1] = "28/11/1975 - NASCE A CONDOR";
    diario->texto[2][1] = "A reunião cria o Sistema Condor. Os países combinam compartilhar arquivos de inteligência e coordenar ações contra seus adversários políticos.";

    diario->titulo[2][2] = "25/06/1976 - UMA REDE INTERNACIONAL";
    diario->texto[2][2] = "Relatório secreto da CIA: a Condor amplia sua atuação com operações clandestinas fora da América do Sul. O Brasil também participa, ameaçando opositores no exílio.";

    reiniciar_diario(diario);
    return true;
}

void reiniciar_diario(Diario* diario) { // marca todos os documentos como não coletados e apaga o aviso
    for (int i = 0; i < TOTAL_DOCUMENTOS; i++) {
        diario->coletado[i] = false;
    }
    diario->aviso = 0;
}

void coletar_documento(Diario* diario, int numero) { // guarda o documento no diário e mostra o aviso
    if (numero < 0 || numero >= TOTAL_DOCUMENTOS) {
        return;
    }
    diario->coletado[numero] = true;
    diario->aviso = AVISO_FRAMES;
}

void atualizar_aviso(Diario* diario) { // faz o aviso ir sumindo com o tempo
    if (diario->aviso > 0) {
        diario->aviso--;
    }
}

void desenhar_aviso(Diario* diario, float disp_x) { // desenha a notificação
    if (diario->aviso <= 0) {
        return;
    }

    const char* linhas[AVISO_LINHAS] = { "NOVA INFORMAÇÃO", "CONFIDENCIAL COLETADA.", "APERTE P PARA", "VER OS DETALHES." };

    ALLEGRO_COLOR branco = al_map_rgb(255, 255, 255);
    ALLEGRO_COLOR vermelho = al_map_rgb(255, 0, 0);

    float altura_linha = al_get_font_line_height(diario->fonte_aviso) + 6;
    float margem = 14;

    float larg_texto = 0;

    for (int i = 0; i < AVISO_LINHAS; i++) {
        float larg = al_get_text_width(diario->fonte_aviso, linhas[i]);

        if (larg > larg_texto) {
            larg_texto = larg;
        }
    }

    float w = larg_texto + margem * 2;
    float h = altura_linha * AVISO_LINHAS + margem * 2 - 6;
    float x = disp_x - w - 10;
    float y = 10;

    al_draw_filled_rectangle(x, y, x + w, y + h, al_map_rgb(20, 20, 20));
    al_draw_rectangle(x, y, x + w, y + h, vermelho, 3);

    for (int i = 0; i < AVISO_LINHAS; i++) {
        ALLEGRO_COLOR cor = branco;

        if (i >= 2) {
            cor = vermelho;
        }
        al_draw_text(diario->fonte_aviso, cor, x + margem, y + margem + i * altura_linha, 0, linhas[i]);
    }
}

void desenhar_diario(Diario* diario, float disp_x) { // desenha o contexto e os documentos coletados
    ALLEGRO_COLOR branco = al_map_rgb(255, 255, 255);
    ALLEGRO_COLOR vermelho = al_map_rgb(255, 0, 0);
    ALLEGRO_COLOR cinza = al_map_rgb(120, 120, 120);

    int total = 0;

    for (int i = 0; i < TOTAL_DOCUMENTOS; i++) {
        if (diario->coletado[i]) {
            total++;
        }
    }

    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_text(diario->fonte_titulo, vermelho, disp_x / 2, 40, ALLEGRO_ALIGN_CENTER, "DIÁRIO");

    al_draw_text(diario->fonte, vermelho, 140, 150, 0, "CONTEXTO");
    al_draw_multiline_text(diario->fonte, branco, 140, 180, 1000, 0, 0, diario->contexto[diario->fase]);

    al_draw_textf(diario->fonte, cinza, 140, 330, 0, "DOCUMENTOS %d/%d", total, TOTAL_DOCUMENTOS);

    for (int i = 0; i < TOTAL_DOCUMENTOS; i++) {
        float y = 370 + i * 90;

        if (diario->coletado[i]) {
            al_draw_text(diario->fonte, vermelho, 140, y, 0, diario->titulo[diario->fase][i]);
            al_draw_multiline_text(diario->fonte, branco, 140, y + 26, 1000, 0, 0, diario->texto[diario->fase][i]);
        }
        else {
            al_draw_text(diario->fonte, cinza, 140, y, 0, "??? DOCUMENTO NÃO ENCONTRADO");
        }
    }

    al_draw_text(diario->fonte, branco, disp_x / 2, 670, ALLEGRO_ALIGN_CENTER, "ESC PARA FECHAR");
}

int atualizar_telas(int tela, Menu* menu, Menu* pausa, Menu* gameover, unsigned char* key, Mouse* mouse, float disp_x, bool* done) { // trata a tela atual e retorna a tela para onde o jogo vai
    if (tela == TELA_MENU) {
        int acao = atualizar_menu(menu, key, mouse, disp_x);

        if (acao == ACAO_JOGAR) {
            tela = TELA_FASES;
        }
        if (acao == ACAO_RANKING) {
            tela = TELA_RANKING;
        }
        if (acao == ACAO_INSTRUCOES) {
            tela = TELA_INSTRUCOES;
        }
        if (acao == ACAO_CREDITOS) {
            tela = TELA_CREDITOS;
        }
        if (acao == ACAO_SAIR) {
            *done = true;
        }
    }
    else if (tela == TELA_PAUSA) {
        int acao = atualizar_pausa(pausa, key, mouse, disp_x);

        if (acao == ACAO_CONTINUAR) {
            tela = TELA_JOGO;
        }
        if (acao == ACAO_INSTRUCOES) {
            tela = TELA_CONTROLES_PAUSA;
        }
        if (acao == ACAO_VOLTAR_MENU) {
            tela = TELA_MENU;
        }
        if (acao == ACAO_SAIR) {
            *done = true;
        }
    }
    else if (tela == TELA_CONTROLES_PAUSA) {
        if (key[ALLEGRO_KEY_ESCAPE] & KEY_SEEN) {
            tela = TELA_PAUSA;
        }
    }
    else if (tela == TELA_GAMEOVER) {
        int acao = atualizar_gameover(gameover, key, mouse, disp_x);

        if (acao == ACAO_TENTAR_NOVAMENTE) {
            tela = TELA_JOGO;
        }
        if (acao == ACAO_VOLTAR_MENU) {
            tela = TELA_MENU;
        }
    }
    else if (tela == TELA_DIARIO) {
        if (key[ALLEGRO_KEY_ESCAPE] & KEY_SEEN) {
            tela = TELA_JOGO;
        }
    }
    else if (tela == TELA_INSTRUCOES || tela == TELA_CREDITOS) {
        if (key[ALLEGRO_KEY_ESCAPE] & KEY_SEEN) {
            tela = TELA_MENU;
        }
    }

    limpar_teclas(key); // zera cliques e apertos para não valerem na proxima tela
    limpar_mouse(mouse);
    return tela;
}

void desenhar_telas(int tela, Menu* menu, Menu* pausa, TelaTexto* instrucoes, TelaTexto* creditos, Diario* diario, float disp_x) { // desenha a tela atual
    if (tela == TELA_MENU) {
        desenhar_menu(menu, disp_x);
    }
    else if (tela == TELA_INSTRUCOES || tela == TELA_CONTROLES_PAUSA) {
        desenhar_tela_texto(instrucoes, menu->fonte_titulo, menu->fonte_botao, disp_x);
    }
    else if (tela == TELA_CREDITOS) {
        desenhar_tela_texto(creditos, menu->fonte_titulo, menu->fonte_botao, disp_x);
    }
    else if (tela == TELA_DIARIO) {
        desenhar_diario(diario, disp_x);
    }
}