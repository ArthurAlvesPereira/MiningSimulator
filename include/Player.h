#ifndef PLAYER_H
#define PLAYER_H

#include <GL/glut.h>

class Player {
public:
    // Posição do jogador no mundo (X, Z)
    // Y não precisa pois ele anda no chão
    float x, z;
    
    // Rotação (para onde ele está olhando)
    float angle;

    // Construtor
    Player();

    // Funções
    void draw();
    void move(float dx, float dz);
};

#endif