#include "Player.h"
#include <math.h>

Player::Player() {
    x = 1.0f; 
    z = 1.0f;
    angle = 0.0f;
}

void Player::draw() {
    glPushMatrix();
        glTranslatef(x, 0.0, z);
        
        // Corpo
        glColor3f(0.0, 0.0, 1.0);
        glTranslatef(0.0, 0.5, 0.0);
        glutSolidCube(0.6); 

        // Cabeça
        glColor3f(1.0, 1.0, 1.0);
        glTranslatef(0.0, 0.6, 0.0);
        glutSolidSphere(0.2, 20, 20);
    glPopMatrix();
}

// AQUI A MUDANÇA: Recebe o map e checa colisão
void Player::move(float dx, float dz, Map &map) {
    float novaX = x + dx;
    float novaZ = z + dz;

    // Só anda se o mapa disser que é "walkable" (andável)
    if (map.isWalkable(novaX, novaZ)) {
        x = novaX;
        z = novaZ;
    }
}