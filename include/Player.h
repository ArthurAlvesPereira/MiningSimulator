#ifndef PLAYER_H
#define PLAYER_H

#include <GL/glut.h>
#include "Map.h" // <--- IMPORTANTE: Incluir o Map.h aqui

class Player {
public:
    float x, z;
    float angle;

    Player();

    void draw();
    
    // ATENÇÃO AQUI: Adicionamos "Map &map"
    void move(float dx, float dz, Map &map); 
};

#endif