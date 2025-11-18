#include "Player.h"
#include <math.h> // Para seno/cosseno se precisar depois

Player::Player() {
    // Começa no centro
    x = 0.0f;
    z = 0.0f;
    angle = 0.0f;
}

void Player::move(float dx, float dz) {
    x += dx;
    z += dz;
}

void Player::draw() {
    glPushMatrix(); // Salva a matriz atual
        
        // Move o jogador para a posição X, Z dele
        glTranslatef(x, 0.0, z);
        
        // --- Desenho do Corpo (Cubo Azul) ---
        glColor3f(0.0, 0.0, 1.0); // Azul
        glTranslatef(0.0, 0.5, 0.0); // Levanta metade do tamanho para ficar no chão
        glutSolidCube(1.0);

        // --- Desenho da Cabeça (Esfera Branca) ---
        // Hierarquia simples: A cabeça é desenhada relativa ao corpo
        glColor3f(1.0, 1.0, 1.0); // Branco
        glTranslatef(0.0, 0.8, 0.0); // Sobe mais um pouco
        glutSolidSphere(0.3, 20, 20); // Raio 0.3

        // --- (Futuro) Aqui desenharemos o braço ---

    glPopMatrix(); // Restaura a matriz (para não afetar o resto do mundo)
}