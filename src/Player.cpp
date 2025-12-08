#include "Player.h"
#include <math.h>

Player::Player() {
    x = 1.0f; 
    z = 1.0f;
    angle = 0.0f;

    isMining = false;
    armAngle = 0.0f;
    miningState = 0;
    targetedBlock = nullptr;
    equippedItem = ITEM_PICKAXE;
}

void Player::setEquippedItem(ItemType item) {
    equippedItem = item;
}

void Player::startMining(Map &map) {
    // Só pode minerar se estiver com a picareta equipada
    if (equippedItem != ITEM_PICKAXE) {
        printf("Você precisa equipar a picareta para minerar!\n");
        return;
    }
    
    if (!isMining) {
        targetedBlock = map.getBlockInFront(x, z, angle);

        if (targetedBlock != nullptr) {
            isMining = true;
            miningState = 1; // Começa a subir
            printf("Started Mining Block\n");
        } else {
            printf("No block to mine in front\n");
        }

    }
}

void Player::updateMining() {
    if (isMining) {
        float angleSpeed = 2.0f;
        if (miningState == 1) { // Subindo
            armAngle -= angleSpeed;
            if (armAngle <= -90.0f) {
                armAngle = -90.0f;
                miningState = 2; // Começa a descer
            }
        } else if (miningState == 2) { // Descendo (HIT)
            armAngle += angleSpeed;
            if (armAngle >= 0.0f) {
                armAngle = 0.0f;

                if (targetedBlock != nullptr && targetedBlock->currentLife > 0) {
                    targetedBlock->currentLife--;
                    printf("HIT! Block Life: %d/%d\n", targetedBlock->currentLife, targetedBlock->maxLife);

                    if (targetedBlock->currentLife <= 0) {
                        targetedBlock->currentLife = 0;
                        miningState = 0; // Parado
                        printf("Block Destroyed!\n");
                    }

                    isMining = false; // Termina a mineração após o hit
                    miningState = 0; // Parado
                    targetedBlock = nullptr;

                } else {
                    isMining = false; // Termina a mineração se o bloco já foi destruído
                    miningState = 0; // Parado
                    targetedBlock = nullptr;
                    printf("No block to mine in front\n");
                }
            }
        }
    }
    glutPostRedisplay();
}

void Player::placeTorch(Map &map) {
    // Só pode colocar tocha se estiver com ela equipada
    if (equippedItem != ITEM_TORCH) {
        printf("Você precisa equipar a tocha para colocar!\n");
        return;
    }
    
    // Pega a posição do player em coordenadas de grid
    int gridX = (int)(x + 0.5f);
    int gridZ = (int)(z + 0.5f);
    
    // Adiciona a tocha na posição do player
    map.addTorch(gridX, gridZ);
    printf("Tocha colocada em (%d, %d)\n", gridX, gridZ);
}

void Player::draw() {
    glPushMatrix();
        // 1. Posiciona o Player no Mundo
        glTranslatef(x, 0.0, z);
        
        // 2. Rotaciona o Player (Baseado no ângulo da câmera)
        glRotatef(angle * 57.2958f, 0.0, 1.0, 0.0);

        // --- TRONCO (Raiz do corpo) ---
        glPushMatrix();
            glColor3f(0.0, 0.0, 1.0); // Azul
            glTranslatef(0.0, 0.5, 0.0);
            glutSolidCube(0.6); 

            // --- BRAÇO DIREITO (Filho do Tronco) ---
            glPushMatrix();
                glColor3f(1.0, 0.8, 0.6);    // Cor de pele
                glTranslatef(0.35, 0.2, 0.1); // Move para a direita do tronco

                glRotatef(armAngle, 1.0, 0.0, 0.0);

                glTranslatef(0.0, -0.3, 0.2); // Move para baixo do ombro

                glScalef(0.3, 0.8, 0.3);     // Estica para virar um braço
                glutSolidCube(1.0);          // Desenha
            glPopMatrix();
            
            // --- ITEM NA MÃO (Filho do Tronco) ---
            glPushMatrix();
                glTranslatef(0.35, 0.2, 0.1);
                glRotatef(armAngle, 1.0, 0.0, 0.0);
                glTranslatef(0.0, -0.6, 0.4);
                
                // Desenha item baseado no equipado
                if (equippedItem == ITEM_PICKAXE) {
                    // Cabo da picareta
                    glColor3f(0.6f, 0.3f, 0.1f);
                    glPushMatrix();
                        glScalef(0.05, 0.5, 0.05);
                        glutSolidCube(1.0);
                    glPopMatrix();
                    
                    // Cabeça da picareta
                    glColor3f(0.5f, 0.5f, 0.5f);
                    glPushMatrix();
                        glTranslatef(0.0, 0.3, 0.0);
                        glScalef(0.3, 0.1, 0.1);
                        glutSolidCube(1.0);
                    glPopMatrix();
                    
                } else if (equippedItem == ITEM_TORCH) {
                    // Cabo da tocha
                    glColor3f(0.4f, 0.2f, 0.0f);
                    glPushMatrix();
                        glScalef(0.03, 0.4, 0.03);
                        glutSolidCube(1.0);
                    glPopMatrix();
                    
                    // Chama da tocha
                    glColor3f(1.0f, 0.8f, 0.0f);
                    glPushMatrix();
                        glTranslatef(0.0, 0.25, 0.0);
                        glutSolidSphere(0.06, 10, 10);
                    glPopMatrix();
                }
            glPopMatrix();

            // --- CABEÇA (Filha do Tronco) ---
            glPushMatrix();
                glColor3f(1.0, 1.0, 1.0);    // Branco
                glTranslatef(0.0, 0.6, 0.0); // Move para cima do tronco
                glutSolidSphere(0.2, 20, 20);

                // --- OLHOS (Filhos da Cabeça) ---
                glColor3f(0.0, 0.0, 0.0); // Preto
                
                // Olho Direito
                glPushMatrix();
                    glTranslatef(0.08, 0.05, -0.15); // Frente e Direita
                    glutSolidSphere(0.03, 10, 10);
                glPopMatrix();

                // Olho Esquerdo
                glPushMatrix();
                    glTranslatef(-0.08, 0.05, -0.15); // Frente e Esquerda
                    glutSolidSphere(0.03, 10, 10);
                glPopMatrix();

            glPopMatrix(); // Fim da Cabeça

        glPopMatrix(); // Fim do Tronco

    glPopMatrix(); // Fim do Player
}

// Recebe o map e checa colisão com as bordas
void Player::move(float dx, float dz, Map &map) {
    float padding = 0.25f; // Um pouco menor que 0.3 para evitar prender nos cantos exatos

    // Tenta mover em X
    float novaX = x + dx;
    if (map.isWalkable(novaX - padding, z - padding) &&
        map.isWalkable(novaX + padding, z - padding) &&
        map.isWalkable(novaX + padding, z + padding) &&
        map.isWalkable(novaX - padding, z + padding)) {
        x = novaX;
    }

    // Tenta mover em Z
    float novaZ = z + dz;
    if (map.isWalkable(x - padding, novaZ - padding) &&
        map.isWalkable(x + padding, novaZ - padding) &&
        map.isWalkable(x + padding, novaZ + padding) &&
        map.isWalkable(x - padding, novaZ + padding)) {
        z = novaZ;
    }
}