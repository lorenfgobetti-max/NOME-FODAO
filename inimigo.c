#include "inimigo.h"
#include <stdlib.h>

void inicializar_inimigos(Inimigo inimigos[], Tiro tiros_inimigos[], int *inimigos_lancados, int *cooldown_spawn, int *cooldown_tiro) {
    *inimigos_lancados = 0;
    *cooldown_spawn = 60;
    *cooldown_tiro = 40;

    for (int i = 0; i < LIMITE_MAX_INIMIGOS; i++) {
        inimigos[i].largura = 20;
        inimigos[i].altura = 30;
        inimigos[i].x = 0;
        inimigos[i].y = 0;
        inimigos[i].vel_x = (rand() % 2 == 0 ? 0.9 : -0.9);
        inimigos[i].vel_y = 0.5;
        inimigos[i].ativo = false;
        inimigos[i].surgiu = false;

        // inicializacao dos atributos do inimigo azul
        inimigos[i].tipo = 0;
        inimigos[i].tiros_restantes = 0;
        inimigos[i].intervalo_rajada = 0;
    }

    for (int i = 0; i < MAX_TIROS_INIMIGOS; i++) {
        tiros_inimigos[i].ativo = false;
        tiros_inimigos[i].vel_y = 4.5;
        tiros_inimigos[i].largura = 4;
        tiros_inimigos[i].altura = 10;
    }
}

void atualizar_inimigos(Inimigo inimigos[], Tiro tiros_inimigos[], int inimigos_nesta_fase, int *inimigos_lancados, int *cooldown_spawn, int *cooldown_tiro, Jogador *player, Tiro tiros[], bool *game_over, bool *vitoria, ALLEGRO_SAMPLE *som_explosao, int max_tiros_fase, int nfase) {

    // Spawn dinâmico
    if (*inimigos_lancados < inimigos_nesta_fase) {
        if (*cooldown_spawn > 0) {
            (*cooldown_spawn)--;
        } else {
            int idx = *inimigos_lancados;
            inimigos[idx].x = rand() % (WIDTH - inimigos[idx].largura);
            inimigos[idx].y = -20;
            inimigos[idx].ativo = true;
            inimigos[idx].surgiu = true;

            inimigos[idx].sprite = rand() % 4; //define qual das 4 opçoes vai ser

            if (nfase >= 9) {
                inimigos[idx].tipo = 2; // Roxo (Trídente)
            } else if (nfase >= 5) {
                inimigos[idx].tipo = 1; // Azul (Rajada)
            } else {
                inimigos[idx].tipo = 0; // Laranja (Normal)
            }

            inimigos[idx].tiros_restantes = 0;
            inimigos[idx].intervalo_rajada = 0;

            (*inimigos_lancados)++;
            *cooldown_spawn = 40 + rand() % 80;
        }
    }

    // movimentacao
    int inimigos_vivos_ou_por_vir = inimigos_nesta_fase;
    for (int i = 0; i < inimigos_nesta_fase; i++) {
        if (inimigos[i].surgiu && !inimigos[i].ativo) {
            inimigos_vivos_ou_por_vir--;
        }

        if (inimigos[i].ativo) {
            inimigos[i].y += inimigos[i].vel_y;
            inimigos[i].x += inimigos[i].vel_x;

            if (inimigos[i].x <= 0 || inimigos[i].x >= WIDTH - inimigos[i].largura) {
                inimigos[i].vel_x = -inimigos[i].vel_x;
            }

            if (inimigos[i].y + inimigos[i].altura >= player->y) {
                *game_over = true;
            }
        }
    }

    if (inimigos_vivos_ou_por_vir == 0 && *inimigos_lancados == inimigos_nesta_fase) {
        *vitoria = true;
    }

    // --- SISTEMA DE TIRO ---

    // 1. controla as rajadas contínuas dos inimigos azuis
    for (int i = 0; i < inimigos_nesta_fase; i++) {
        if (inimigos[i].ativo && inimigos[i].tipo == 1 && inimigos[i].tiros_restantes > 0) {
            if (inimigos[i].intervalo_rajada > 0) {
                inimigos[i].intervalo_rajada--;
            } else {
                // Dispara o próximo tiro pendente usando o limite dinâmico da fase
                for (int k = 0; k < max_tiros_fase; k++) {
                    if (!tiros_inimigos[k].ativo) {
                        tiros_inimigos[k].x = inimigos[i].x + (inimigos[i].largura / 2.0);
                        tiros_inimigos[k].y = inimigos[i].y + inimigos[i].altura;
                        tiros_inimigos[k].ativo = true;

                        inimigos[i].tiros_restantes--;
                        inimigos[i].intervalo_rajada = 8; // Intervalo entre os 3 tiros
                        break;
                    }
                }
            }
        }
    }

    // 2. cooldown geral para escolher uma NOVA nave para comecar a atirar
    if (*cooldown_tiro > 0) (*cooldown_tiro)--;

    if (*cooldown_tiro == 0) {
        int ativos_indices[LIMITE_MAX_INIMIGOS];
        int qtd_ativos = 0;

        for (int i = 0; i < inimigos_nesta_fase; i++) {
            if (inimigos[i].ativo && inimigos[i].tiros_restantes == 0) {
                ativos_indices[qtd_ativos] = i;
                qtd_ativos++;
            }
        }

        if (qtd_ativos > 0) {
            int sorteado = ativos_indices[rand() % qtd_ativos];
            int tipo_inimigo = inimigos[sorteado].tipo;

            if (tipo_inimigo == 1) {
                // Inimigo Azul: configura rajada
                inimigos[sorteado].tiros_restantes = 2;
                inimigos[sorteado].intervalo_rajada = 8;

                // Dispara o primeiro tiro da rajada
                for (int k = 0; k < max_tiros_fase; k++) {
                    if (!tiros_inimigos[k].ativo) {
                        tiros_inimigos[k].x = inimigos[sorteado].x + (inimigos[sorteado].largura / 2.0);
                        tiros_inimigos[k].y = inimigos[sorteado].y + inimigos[sorteado].altura;
                        tiros_inimigos[k].vel_x = 0;
                        tiros_inimigos[k].vel_y = tiros_inimigos[k].vel_y;
                        tiros_inimigos[k].ativo = true;
                        break;
                    }
                }
                *cooldown_tiro = 60 + rand() % 40;
            }
            else if (tipo_inimigo == 2) {
                // --- INIMIGO ROXO: DISPARO TRIPLO ---
                int tiros_gerados = 0;
                //velocidades horizontais
                float direcoes_x[] = {-1.2, 0.0, 1.2};

                for (int d = 0; d < 3; d++) {
                    for (int k = 0; k < max_tiros_fase; k++) {
                        if (!tiros_inimigos[k].ativo) {
                            tiros_inimigos[k].x = inimigos[sorteado].x + (inimigos[sorteado].largura / 2.0);
                            tiros_inimigos[k].y = inimigos[sorteado].y + inimigos[sorteado].altura;
                            tiros_inimigos[k].vel_x = direcoes_x[d];
                            tiros_inimigos[k].vel_y = tiros_inimigos[k].vel_y - 0.5; // diagonal = mais rapido entao diminuir a velocidade
                            if (tiros_inimigos[k].vel_y <= 0.7) tiros_inimigos[k].vel_y = 0.7;
                            tiros_inimigos[k].ativo = true;
                            tiros_gerados++;
                            break;
                        }
                    }
                }
                *cooldown_tiro = 50 + rand() % 40; // Tempo de recarga do roxo
            }
            else {
                // Inimigo Laranja Comum
                for (int k = 0; k < max_tiros_fase; k++) {
                    if (!tiros_inimigos[k].ativo) {
                        tiros_inimigos[k].x = inimigos[sorteado].x + (inimigos[sorteado].largura / 2.0);
                        tiros_inimigos[k].y = inimigos[sorteado].y + inimigos[sorteado].altura;
                        tiros_inimigos[k].vel_x = 0;
                        tiros_inimigos[k].vel_y = tiros_inimigos[k].vel_y;
                        tiros_inimigos[k].ativo = true;
                        break;
                    }
                }
                *cooldown_tiro = 30 + rand() % 50;
            }
        }
    }

    // Atualização dos projéteis inimigos e colisão (Limitado por max_tiros_fase)
    for (int i = 0; i < max_tiros_fase; i++) {
        if (tiros_inimigos[i].ativo) {
            tiros_inimigos[i].y += tiros_inimigos[i].vel_y;
            tiros_inimigos[i].x += tiros_inimigos[i].vel_x;
            if (tiros_inimigos[i].y > HEIGHT || tiros_inimigos[i].x < 0 || tiros_inimigos[i].x > WIDTH) tiros_inimigos[i].ativo = false;

            if (tiros_inimigos[i].ativo &&
                tiros_inimigos[i].x >= player->x &&
                tiros_inimigos[i].x <= player->x + player->largura &&
                tiros_inimigos[i].y >= player->y &&
                tiros_inimigos[i].y <= player->y + player->altura) {

                tiros_inimigos[i].ativo = false;
                player->vidas--;
                if (som_explosao) al_play_sample(som_explosao, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
                if (player->vidas <= 0) *game_over = true;
            }
        }
    }

    // Colisões: Tiro do jogador vs Inimigos
    for (int i = 0; i < inimigos_nesta_fase; i++) {
        if (inimigos[i].ativo) {
            for (int t = 0; t < MAX_TIROS; t++) {
                if (tiros[t].ativo) {
                    if (tiros[t].x >= inimigos[i].x &&
                        tiros[t].x <= inimigos[i].x + inimigos[i].largura &&
                        tiros[t].y >= inimigos[i].y &&
                        tiros[t].y <= inimigos[i].y + inimigos[i].altura) {

                        inimigos[i].ativo = false;
                        tiros[t].ativo = false;
                        if (som_explosao) al_play_sample(som_explosao, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
                    }
                }
            }
        }
    }
}

// FUNÇÕES PARA O CHEFÃO DA FASE 4

void inicializar_chefao(Chefao *chefe, int nfase) {
    chefe->ativo = true;
    chefe->tipo = nfase / 4;
    if (nfase == 4) {
        chefe->largura = 400;
        chefe->altura = 90;
        chefe->x = (WIDTH / 2) - (chefe->largura / 2);
        chefe->y = 60;
        chefe->vida = 25;
        chefe->ativo = true;
        chefe->vel_x = 0.8;

        chefe->cooldown_tiro_comum = 40;
        chefe->cooldown_carregamento = 180;
        chefe->tempo_raio_ativo = 0;
        chefe->tempo_carregamento = 0;
        chefe->raio_carregando = false;
        chefe->raio_ligado = false;
    }
    else if (nfase == 8) {
        chefe->largura = 400;
        chefe->altura = 100;
        chefe->x = (WIDTH / 2) - (chefe->largura / 2);
        chefe->y = 60;
        chefe->vida = 40;
        chefe->vel_x = 0.5;

        chefe->cooldown_tiro_comum = 40;
        chefe->cooldown_carregamento = 180;
        chefe->tempo_raio_ativo = 0;
        chefe->tempo_carregamento = 0;
        chefe->raio_carregando = false;
        chefe->raio_ligado = false;

        chefe->cooldown_tiro_comum = 50;
        chefe->disparos_rajada = 0;
        chefe->cooldown_rajada = 0;

        // Módulo Esquerdo Grande
        chefe->mod_esquerdo.largura = 80;
        chefe->mod_esquerdo.altura = 40;
        chefe->mod_esquerdo.solto = false;
        chefe->mod_esquerdo.vel_y = 1.5;
        chefe->mod_esquerdo.vel_x = 1.3;
        chefe->mod_esquerdo.cooldown_tiro = 40;
        chefe->mod_esquerdo.vida = 20;
        chefe->mod_esquerdo.ativo = true;

        // Módulo Direito Grande
        chefe->mod_direito.largura = 80;
        chefe->mod_direito.altura = 40;
        chefe->mod_direito.solto = false;
        chefe->mod_direito.vel_y = 1.5;
        chefe->mod_direito.vel_x = 1.3;
        chefe->mod_direito.cooldown_tiro = 55;
        chefe->mod_direito.vida = 20;
        chefe->mod_direito.ativo = true;
    }
}

void atualizar_chefao(Chefao *chefe, Tiro tiros[], Tiro tiros_inimigos[], Jogador *player, bool *game_over, bool *vitoria, ALLEGRO_SAMPLE *som_explosao, int nfase) {
    if (!chefe->ativo) return;

    // 1. Movimentação horizontal do Chefão
    chefe->x += chefe->vel_x;
    if (chefe->x <= 0 || chefe->x >= WIDTH - chefe->largura) {
        chefe->vel_x = -chefe->vel_x;
    }

    // 2. Movimentação e atualização dos Tiros Inimigos (Mecanismo do Chefão)
    for (int i = 0; i < MAX_TIROS_INIMIGOS; i++) {
        if (tiros_inimigos[i].ativo) {
            tiros_inimigos[i].y += 4;

            if (tiros_inimigos[i].y > HEIGHT) {
                tiros_inimigos[i].ativo = false;
            }

            // Colisão do tiro comum do chefe com o Player (AABB)
            if (tiros_inimigos[i].ativo &&
                tiros_inimigos[i].x + tiros_inimigos[i].largura >= player->x &&
                tiros_inimigos[i].x <= player->x + player->largura &&
                tiros_inimigos[i].y + tiros_inimigos[i].altura >= player->y &&
                tiros_inimigos[i].y <= player->y + player->altura) {

                tiros_inimigos[i].ativo = false;
                player->vidas--;
                if (som_explosao) al_play_sample(som_explosao, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
                if (player->vidas <= 0) *game_over = true;
            }
        }
    }

    if (nfase == 4) {
        // 3. Lógica dos Módulos Pequenos (Criar/Disparar tiros comuns)
        int pos_pequenos[] = {118, 158, 238, 278};
        if (chefe->cooldown_tiro_comum > 0) {
            chefe->cooldown_tiro_comum--;
        } else {
            for (int k = 0; k < MAX_TIROS_INIMIGOS; k++) {
                if (!tiros_inimigos[k].ativo) {
                    tiros_inimigos[k].largura = 6;
                    tiros_inimigos[k].altura = 16;

                    tiros_inimigos[k].x = chefe->x + pos_pequenos[rand() % 4];
                    tiros_inimigos[k].y = chefe->y + chefe->altura + 20;
                    tiros_inimigos[k].ativo = true;

                    chefe->cooldown_tiro_comum = 35 + rand() % 25;
                    break;
                }
            }
        }

        // 4. Lógica dos Módulos Grandes (Raio Laser por 0.5 segundos)
        if (!chefe->raio_carregando) {
            if (chefe->cooldown_carregamento > 0) {
                chefe->cooldown_carregamento--;
            } else {
                chefe->raio_carregando = true;
                chefe->tempo_carregamento = 30;
            }
        } else {
            if (chefe->tempo_carregamento > 0) {
                chefe->tempo_carregamento--;
            } else {
                if (!chefe->raio_ligado) {
                    chefe->raio_ligado = true;
                    chefe->tempo_raio_ativo = 60;
                } else {
                    if (chefe->tempo_raio_ativo > 0) {
                        chefe->tempo_raio_ativo--;

                        float raio1_x_inicio = chefe->x + 40;
                        float raio1_x_fim = chefe->x + 40 + 30;

                        float raio2_x_inicio = chefe->x + 340;
                        float raio2_x_fim = chefe->x + 340 + 30;

                        bool colidindo_raio1 = (player->x + player->largura >= raio1_x_inicio && player->x <= raio1_x_fim);
                        bool colidindo_raio2 = (player->x + player->largura >= raio2_x_inicio && player->x <= raio2_x_fim);

                        if ((colidindo_raio1 || colidindo_raio2) && (player->y >= chefe->y + chefe->altura)) {
                            if (chefe->tempo_raio_ativo % 15 == 0) {
                                player->vidas--;
                                if (som_explosao) al_play_sample(som_explosao, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
                                if (player->vidas <= 0) *game_over = true;
                            }
                        }
                    } else {
                        chefe->raio_ligado = false;
                        chefe->raio_carregando = false;
                        chefe->cooldown_carregamento = 180;
                    }
                }
            }
        }

        // 5. Colisão: Tiros do jogador contra o corpo do Chefão
        for (int t = 0; t < MAX_TIROS; t++) {
            if (tiros[t].ativo) {
                if (tiros[t].x + tiros[t].largura >= chefe->x && tiros[t].x <= chefe->x + 400 && tiros[t].y + tiros[t].altura >= chefe->y && tiros[t].y <= chefe->y + 90) {
                    tiros[t].ativo = false;
                    chefe->vida--;

                    if (chefe->vida <= 0) {
                        chefe->ativo = false;
                        if (som_explosao) al_play_sample(som_explosao, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
                        *vitoria = true;
                    }
                }
            }
        }
    }

    //CHEFAO AZUL

    else if (nfase == 8) {
        // Módulos pequenos atirando reto
        int pos_pequenos[] = {118, 158, 238, 278};
        if (chefe->cooldown_tiro_comum > 0) {
            chefe->cooldown_tiro_comum--;
        } else {
            for (int k = 0; k < MAX_TIROS_INIMIGOS; k++) {
                if (!tiros_inimigos[k].ativo) {
                    tiros_inimigos[k].largura = 5;
                    tiros_inimigos[k].altura = 12;
                    tiros_inimigos[k].x = chefe->x + pos_pequenos[rand() % 4];
                    tiros_inimigos[k].y = chefe->y + chefe->altura;
                    tiros_inimigos[k].vel_y = 4.5;
                    tiros_inimigos[k].ativo = true;
                    chefe->cooldown_tiro_comum = 10 + rand() % 30;
                    break;
                }
            }
        }
        // Ativa o gatilho de soltar os módulos se a vida cair para 20 de vida ou menos

        if (chefe->vida <= 20) {
            chefe->mod_direito.solto = true;
            chefe->mod_esquerdo.solto = true;
        }

        // COMPORTAMENTO ENQUANTO PRESO (VIDA > 20)
        if (!chefe->mod_esquerdo.solto) {
            // Segue o corpo principal
            chefe->mod_esquerdo.x = chefe->x + 10;
            chefe->mod_esquerdo.y = chefe->y + chefe->altura - 20;

            chefe->mod_direito.x = chefe->x + chefe->largura - 90;
            chefe->mod_direito.y = chefe->y + chefe->altura - 20;

            // Lasers nos Módulos Grandes Fixos
            if (!chefe->raio_carregando) {
                if (chefe->cooldown_carregamento > 0) chefe->cooldown_carregamento--;
                else { chefe->raio_carregando = true; chefe->tempo_carregamento = 30; }
            } else {
                if (chefe->tempo_carregamento > 0) chefe->tempo_carregamento--;
                else {
                    if (!chefe->raio_ligado) { chefe->raio_ligado = true; chefe->tempo_raio_ativo = 60; }
                    else {
                        if (chefe->tempo_raio_ativo > 0) {
                            chefe->tempo_raio_ativo--;
                            float r1_i = chefe->mod_esquerdo.x; float r1_f = chefe->mod_esquerdo.x + chefe->mod_esquerdo.largura;
                            float r2_i = chefe->mod_direito.x; float r2_f = chefe->mod_direito.x + chefe->mod_direito.largura;
                            if (((player->x + player->largura >= r1_i && player->x <= r1_f) || (player->x + player->largura >= r2_i && player->x <= r2_f)) && (player->y >= chefe->y + chefe->altura)) {
                                if (chefe->tempo_raio_ativo % 15 == 0) {
                                    player->vidas--;
                                    if (som_explosao) al_play_sample(som_explosao, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
                                    if (player->vidas <= 0) *game_over = true;
                                }
                            }
                        } else { chefe->raio_ligado = false; chefe->raio_carregando = false; chefe->cooldown_carregamento = 180; }
                    }
                }
            }
        }
        // COMPORTAMENTO APÓS SOLTAR (VIDA <= 20)
        else {
            chefe->raio_ligado = false; // Corta os lasers de vez
            chefe->raio_carregando = false;

            //--------------------------
            //FUNCOES DO MODULO DIREITO
            //--------------------------
            if (chefe->mod_direito.ativo) {
                //DESLOCAMENTO PARA BAIXO
                if (chefe->mod_direito.y < HEIGHT/2 - 50) {chefe->mod_direito.y += chefe->mod_direito.vel_y;}

                //DESLOCAMENTO LATERAL
                if (chefe->mod_direito.y >= 190) {
                    chefe->mod_direito.x += chefe->mod_direito.vel_x;

                    if (chefe->mod_direito.x <= 0 || chefe->mod_direito.x >= WIDTH - chefe->mod_direito.largura) {
                        chefe->mod_direito.vel_x = -chefe->mod_direito.vel_x;
                    }
                }

                // DISPAROS DO MODULO DIREITO SOLTO
                if (chefe->mod_direito.y < HEIGHT) {
                    if (chefe->mod_direito.cooldown_tiro > 0) {chefe->mod_direito.cooldown_tiro--;}
                    else {
                        for (int k = 0; k < MAX_TIROS_INIMIGOS; k++) {
                            if (!tiros_inimigos[k].ativo) {
                                tiros_inimigos[k].largura = 6; tiros_inimigos[k].altura = 15;
                                tiros_inimigos[k].x = chefe->mod_direito.x + (chefe->mod_direito.largura / 2);
                                tiros_inimigos[k].y = chefe->mod_direito.y + chefe->mod_direito.altura;
                                tiros_inimigos[k].vel_y = 5.0;
                                tiros_inimigos[k].ativo = true;
                                chefe->mod_direito.cooldown_tiro = 50;
                                break;
                            }
                        }
                    }
                }

                //COLISAO DO MODULO DIREITO
                for (int t = 0; t < MAX_TIROS; t++) {
                    if (tiros[t].ativo) {
                        if (tiros[t].x + tiros[t].largura >= chefe->mod_direito.x && tiros[t].x <= chefe->mod_direito.x + 80 && tiros[t].y + tiros[t].altura >= chefe->mod_direito.y && tiros[t].y <= chefe->mod_direito.y + 40) {
                            tiros[t].ativo = false;
                            chefe->mod_direito.vida--;
                            if (chefe->mod_direito.vida <= 0) {
                                chefe->mod_direito.ativo = false;
                                if (som_explosao) al_play_sample(som_explosao, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
                            }
                        }
                    }
                }
            }


            //--------------------------
            //FUNCOES DO MODULO ESQUERDO
            //--------------------------
            if (chefe->mod_esquerdo.ativo) {
                //DESLOCAMENTO PARA BAIXO
                if (chefe->mod_esquerdo.y < HEIGHT/2 - 50) {chefe->mod_esquerdo.y += chefe->mod_esquerdo.vel_y;}

                //DESLOCAMENTO LATERAL
                if (chefe->mod_esquerdo.y >= 190) {
                    chefe->mod_esquerdo.x += chefe->mod_esquerdo.vel_x;

                    if (chefe->mod_esquerdo.x <= 0 || chefe->mod_esquerdo.x >= WIDTH - chefe->mod_esquerdo.largura) {
                        chefe->mod_esquerdo.vel_x = -chefe->mod_esquerdo.vel_x;
                    }
                }

                // DISPAROS DO MODULO ESQUERDO SOLTO
                if (chefe->mod_esquerdo.y < HEIGHT) {
                    if (chefe->mod_esquerdo.cooldown_tiro > 0) {chefe->mod_esquerdo.cooldown_tiro--;}
                    else {
                        for (int k = 0; k < MAX_TIROS_INIMIGOS; k++) {
                            if (!tiros_inimigos[k].ativo) {
                                tiros_inimigos[k].largura = 6; tiros_inimigos[k].altura = 15;
                                tiros_inimigos[k].x = chefe->mod_esquerdo.x + (chefe->mod_esquerdo.largura / 2);
                                tiros_inimigos[k].y = chefe->mod_esquerdo.y + chefe->mod_esquerdo.altura;
                                tiros_inimigos[k].vel_y = 5.0;
                                tiros_inimigos[k].ativo = true;
                                chefe->mod_esquerdo.cooldown_tiro = 50;
                                break;
                            }
                        }
                    }
                }

                //COLISAO DO MODULO ESQUERDO
                for (int t = 0; t < MAX_TIROS; t++) {
                    if (tiros[t].ativo) {
                        if (tiros[t].x + tiros[t].largura >= chefe->mod_esquerdo.x && tiros[t].x <= chefe->mod_esquerdo.x + 80 && tiros[t].y + tiros[t].altura >= chefe->mod_esquerdo.y && tiros[t].y <= chefe->mod_esquerdo.y + 40) {
                            tiros[t].ativo = false;
                            chefe->mod_esquerdo.vida--;
                            if (chefe->mod_esquerdo.vida <= 0) {
                                chefe->mod_esquerdo.ativo = false;
                                if (som_explosao) al_play_sample(som_explosao, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
                            }
                        }
                    }
                }
            }
        }

        // 5. Colisão: Tiros do jogador contra o corpo do Chefão
        for (int t = 0; t < MAX_TIROS; t++) {
            if (tiros[t].ativo) {
                if (tiros[t].x + tiros[t].largura >= chefe->x &&
                    tiros[t].x <= chefe->x + 400 &&
                    tiros[t].y + tiros[t].altura >= chefe->y &&
                    tiros[t].y <= chefe->y + 90) {

                    tiros[t].ativo = false;
                    //CHEFAO so perde vida ate a metade ou se ambos modulos estiverem destruidos
                    if ((chefe->vida > 20) || (!chefe->mod_direito.ativo && !chefe->mod_esquerdo.ativo)) {
                        chefe->vida--;
                    }

                    if (chefe->vida <= 0) {
                        chefe->ativo = false;
                        *vitoria = true;
                        if (som_explosao) al_play_sample(som_explosao, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
                    }
                }
            }
        }
    }
}
