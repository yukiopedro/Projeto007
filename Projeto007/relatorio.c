#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h>
#include "relatorio.h"

#define LARGURA_ALTERNATIVA 1000

void iniciar_perguntas(Menu* alternativas, Menu* menu) { // monta o menu das 4 alternativas
    alternativas->fonte_titulo = menu->fonte_titulo;
    alternativas->fonte_botao = al_load_ttf_font("assets/PressStart2P-Regular.ttf", 18, 0);
    alternativas->som = menu->som;

    alternativas->titulo_cima = "";
    alternativas->titulo_baixo = "RELATORIO";

    alternativas->opcao = 0;
    alternativas->total = TOTAL_ALTERNATIVAS;
    alternativas->y_inicial = 290;
    alternativas->espaco = 75;
}

void add_pergunta(Relatorio* r, int fase, int n, const char* enunciado, const char* a, const char* b, const char* c, const char* d, int correta) { // guarda uma pergunta. correta: 0 = A, 1 = B, 2 = C, 3 = D
    r->perguntas[fase][n].enunciado = enunciado;
    r->perguntas[fase][n].alternativas[0] = a;
    r->perguntas[fase][n].alternativas[1] = b;
    r->perguntas[fase][n].alternativas[2] = c;
    r->perguntas[fase][n].alternativas[3] = d;
    r->perguntas[fase][n].correta = correta;
}

void iniciar_relatorio(Relatorio* relatorio) { // escreve as perguntas do relatório de cada fase
    relatorio->fase = 0;

    // fase 1
    add_pergunta(relatorio, 0, 0, "Por que o Sputnik assustou os EUA?",
        "A) Porque ele estava programado para cair em Nova York",
        "B) Porque levava tripulantes armados para a Lua, representando uma ameaça direta",
        "C) Porque bloqueou as rádios americanas, dificultando o acesso à informação",
        "D) Porque significava que a URSS tinha foguetes de longo alcance", 3);

    add_pergunta(relatorio, 0, 1, "Como o sinal do Sputnik 1 era ouvido no rádio?",
        "A) Um bipe repetido, como se fosse uma mensagem subliminar",
        "B) Uma música militar, com informações escondidas na melodia",
        "C) Era a voz de um astronauta russo, transmitindo informações secretas",
        "D) Um ruído sem pausa, como se fosse um sinal de alerta", 0);

    add_pergunta(relatorio, 0, 2, "O que aconteceu com o foguete americano Vanguard em 6 de dezembro de 1957?",
        "A) Chegou à órbita com sucesso",
        "B) Explodiu logo após decolar, deixando os EUA atrás na corrida espacial",
        "C) Foi derrubado pela URSS, próximo da Estratosfera",
        "D) Foi cancelado antes do lançamento, por motivos de segurança", 1);

    // fase 2
    add_pergunta(relatorio, 1, 0, "Como os Estados Unidos descobriram a presença de mísseis soviéticos em Cuba?",
        "A) Por meio de soldados americanos infiltrados nas bases soviéticas",
        "B) Após uma denúncia pública do governo cubano",
        "C) Por fotografias obtidas em voos de reconhecimento com aviões U-2",
        "D) Por uma transmissão de rádio enviada diretamente por Khrushchev", 2);

    add_pergunta(relatorio, 1, 1, "Qual era a principal preocupação dos Estados Unidos ao identificar os mísseis soviéticos em Cuba?",
        "A) A possibilidade de Cuba bloquear o comércio marítimo americano",
        "B) A proximidade dos mísseis nucleares com o território americano",
        "C) A construção de uma base espacial soviética no Caribe",
        "D) A possibilidade de a União Soviética controlar o Canal do Panamá", 1);

    add_pergunta(relatorio, 1, 2, "O que aconteceu durante a Invasão da Baía dos Porcos, em abril de 1961?",
        "A) Tropas soviéticas invadiram Cuba para derrubar Fidel Castro",
        "B) Os Estados Unidos ocuparam Havana e instalaram um novo governo",
        "C) Exilados cubanos, treinados e financiados pela CIA, tentaram invadir Cuba, mas foram derrotados",
        "D) Fidel Castro abandonou o poder após um acordo com os americanos", 2);

	// fase 3
    add_pergunta(relatorio, 2, 0, "Qual era o principal objetivo da Operação Condor?",
        "A) Criar uma aliança econômica entre as ditaduras sul-americanas",
        "B) Compartilhar informações e coordenar a perseguição de opositores políticos",
        "C) Organizar uma defesa militar contra uma possível invasão soviética",
        "D) Derrubar governos aliados da União Soviética na Europa", 1);

    add_pergunta(relatorio, 2, 1, "Onde aconteceu a reunião que deu origem à Operação Condor, em 1975?",
        "A) Buenos Aires, Argentina",
        "B) Brasília, Brasil",
        "C) Santiago, Chile",
        "D) Montevidéu, Uruguai", 2);

    add_pergunta(relatorio, 2, 2, "O que mudou na atuação da Operação Condor com a ampliação de suas atividades?",
        "A) Passou a atuar também em operações clandestinas fora da América do Sul",
        "B) Abandonou o compartilhamento de informações entre os países",
        "C) Transformou-se em uma organização de cooperação econômica",
        "D) Limitou suas operações exclusivamente ao território chileno", 0);
}

void carregar_pergunta(Relatorio* relatorio, Menu* alternativas) { // coloca as alternativas da pergunta atual nos botões
    Pergunta* p = &relatorio->perguntas[relatorio->fase][relatorio->atual];

    for (int i = 0; i < TOTAL_ALTERNATIVAS; i++) {
        alternativas->nomes[i] = p->alternativas[i];
    }
    alternativas->opcao = 0;
    relatorio->respondeu = false;
    relatorio->escolhida = -1;
}

void reiniciar_relatorio(Relatorio* relatorio, Menu* alternativas) { // reinicia o relatorio
    relatorio->atual = 0;
    relatorio->fim = false;
    carregar_pergunta(relatorio, alternativas);
}

bool escolher_alternativa(Menu* alternativas, unsigned char* key, Mouse* mouse, float disp_x) { // igual ao escolher_opcao, mas a área do mouse é a alternativa inteira
    mover_opcao(alternativas, key);

    for (int i = 0; i < alternativas->total; i++) {
        float y = alternativas->y_inicial + i * alternativas->espaco;

        if (mouse_sobre(mouse, disp_x / 2 - LARGURA_ALTERNATIVA / 2, y - 8, LARGURA_ALTERNATIVA, alternativas->espaco - 10)) {
            if (mouse->mexeu) {
                if (alternativas->opcao != i) {
                    tocar_som(alternativas->som, SOM_MOVER);
                }
                alternativas->opcao = i;
            }
            if (mouse->clicou) {
                alternativas->opcao = i;
                tocar_som(alternativas->som, SOM_CONFIRMAR);
                return true;
            }
        }
    }

    if (key[ALLEGRO_KEY_ENTER] & MENU_KEY_SEEN) {
        tocar_som(alternativas->som, SOM_CONFIRMAR);
        return true;
    }
    return false;
}

int atualizar_relatorio(Relatorio* relatorio, Menu* alternativas, Partida* partida, unsigned char* key, Mouse* mouse, float disp_x) { // retorna ao menu quando termina

    if (relatorio->fim) {
        if (key[ALLEGRO_KEY_ENTER] & MENU_KEY_SEEN) {
            tocar_som(alternativas->som, SOM_CONFIRMAR);
            return ACAO_VOLTAR_MENU;
        }
        return ACAO_NENHUMA;
    }

    if (!relatorio->respondeu) { // esperando o palpite
        if (escolher_alternativa(alternativas, key, mouse, disp_x)) {
            relatorio->escolhida = alternativas->opcao;
            relatorio->respondeu = true;

            if (relatorio->escolhida == relatorio->perguntas[relatorio->fase][relatorio->atual].correta) {
                partida->acertos++;
            }
        }
        return ACAO_NENHUMA;
    }

    if (key[ALLEGRO_KEY_ENTER] & MENU_KEY_SEEN) { // já respondeu e viu a correção, vai pra próxima
        tocar_som(alternativas->som, SOM_CONFIRMAR);
        relatorio->atual++;

        if (relatorio->atual >= TOTAL_PERGUNTAS) {
            relatorio->fim = true;
            calcular_pontuacao(partida);
            tocar_som(alternativas->som, SOM_CONCLUSAO);
        }
        else {
            carregar_pergunta(relatorio, alternativas);
        }
    }
    return ACAO_NENHUMA;
}

void desenhar_relatorio(Relatorio* relatorio, Menu* alternativas, Partida* partida, float disp_x, float disp_y) { // desenha as telas
    ALLEGRO_COLOR branco = al_map_rgb(255, 255, 255);
    ALLEGRO_COLOR vermelho = al_map_rgb(255, 0, 0);
    ALLEGRO_COLOR verde = al_map_rgb(0, 200, 0);
    ALLEGRO_COLOR preto = al_map_rgb(0, 0, 0);

    float x1 = disp_x / 2 - 580;
    float x2 = disp_x / 2 + 580;
    float y1 = 40;
    float y2 = 680;

    desenhar_fundo_relatorio();
    al_draw_rectangle(x1, y1, x2, y2, branco, 4);

    if (relatorio->fim) {
        int segundos = partida->frames / 30;

        al_draw_text(alternativas->fonte_titulo, verde, disp_x / 2, y1 + 50, ALLEGRO_ALIGN_CENTER, "MISSÃO CUMPRIDA");
        al_draw_textf(alternativas->fonte_botao, branco, disp_x / 2, 250, ALLEGRO_ALIGN_CENTER, "TEMPO: %02d:%02d", segundos / 60, segundos % 60);
        al_draw_textf(alternativas->fonte_botao, branco, disp_x / 2, 310, ALLEGRO_ALIGN_CENTER, "DOCUMENTOS: %d DE %d", partida->documentos, TOTAL_DOCUMENTOS_FASE);
        al_draw_textf(alternativas->fonte_botao, branco, disp_x / 2, 370, ALLEGRO_ALIGN_CENTER, "ACERTOS: %d DE %d", partida->acertos, TOTAL_PERGUNTAS);
        al_draw_textf(alternativas->fonte_botao, vermelho, disp_x / 2, 450, ALLEGRO_ALIGN_CENTER, "PONTUAÇÃO FINAL: %d", partida->pontuacao);
        al_draw_text(alternativas->fonte_botao, branco, disp_x / 2, 600, ALLEGRO_ALIGN_CENTER, "ENTER PARA CONTINUAR");
        return;
    }

    Pergunta* p = &relatorio->perguntas[relatorio->fase][relatorio->atual];

    al_draw_text(alternativas->fonte_titulo, vermelho, disp_x / 2, y1 + 30, ALLEGRO_ALIGN_CENTER, alternativas->titulo_baixo);
    al_draw_textf(alternativas->fonte_botao, branco, disp_x / 2, 150, ALLEGRO_ALIGN_CENTER, "PERGUNTA %d DE %d", relatorio->atual + 1, TOTAL_PERGUNTAS);
    al_draw_multiline_text(alternativas->fonte_botao, branco, disp_x / 2, 210, 1050, 34, ALLEGRO_ALIGN_CENTER, p->enunciado);

    for (int i = 0; i < alternativas->total; i++) {
        float y = alternativas->y_inicial + i * alternativas->espaco;
        ALLEGRO_COLOR cor = branco;

        if (relatorio->respondeu) {
            if (i == p->correta) {
                cor = verde;
            }
            else if (i == relatorio->escolhida) {
                cor = vermelho;
            }
        }
        else if (i == alternativas->opcao) {
            cor = vermelho;
        }
        al_draw_multiline_text(alternativas->fonte_botao, cor, disp_x / 2, y, LARGURA_ALTERNATIVA, 0, ALLEGRO_ALIGN_CENTER, alternativas->nomes[i]);
    }

    if (relatorio->respondeu) {
        if (relatorio->escolhida == p->correta) {
            al_draw_textf(alternativas->fonte_botao, verde, disp_x / 2, 590, ALLEGRO_ALIGN_CENTER, "CORRETO! +%d PONTOS", PONTOS_POR_ACERTO);
        }
        else {
            al_draw_textf(alternativas->fonte_botao, vermelho, disp_x / 2, 590, ALLEGRO_ALIGN_CENTER, "ERRADO. RESPOSTA CERTA: %c", 'A' + p->correta);
        }
        al_draw_text(alternativas->fonte_botao, branco, disp_x / 2, 635, ALLEGRO_ALIGN_CENTER, "ENTER PARA CONTINUAR");
    }
}