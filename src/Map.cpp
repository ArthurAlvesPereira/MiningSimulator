#include "Map.h"
#include <fstream>
#include <iostream>
#include <cmath>

Map::Map() {
    width = 0;
    height = 0;
}

int getBlockMaxLife(int type) {
    switch(type) {
        case 1: return 2;  // Terra
        case 2: return 3;  // Pedra
        case 3: return 5; // Ouro
        case -1: return 999; // Parede (indestrutível)
        default: return 1; // Vazio ou inválido
    }
}

void Map::loadFromFile(const char* filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        printf("Failed to open map file: %s\n", filename);
        return;
    }

    file >> width >> height;

    grid.resize(width);
    for (int i = 0; i< width; i++) {
        grid[i].resize(height);
    }

    //Leitura matriz

    for(int z = 0; z < height; z++) {
        for(int x = 0; x < width; x++) {
            int tipo;
            file >> tipo;
            grid[x][z].type = tipo;
            grid[x][z].maxLife = getBlockMaxLife(tipo);
            grid[x][z].currentLife = grid[x][z].maxLife;
        }
    }

    file.close();
    printf("Map loaded from file: %s\nSize: %dx%d\n", filename, width, height);

}

void Map::draw() {
    for(int x=0; x<width; x++) {
        for(int z=0; z<height; z++) {
            
            Block& bloco = grid[x][z];
            
            if(bloco.type != 0 && bloco.currentLife > 0) {
                glPushMatrix();
                    glTranslatef(x, 0.5, z);
                    
                    // Calcula a escala baseada na vida
                    float lifePercent = (float)bloco.currentLife / (float)bloco.maxLife;
                    float scale = 0.3f + (0.7f * lifePercent); // Evita que fique muito pequeno ***VER AQUI***

                    glScalef(scale,scale,scale);

                    switch(bloco.type) {
                        case -1: glColor3f(0.2, 0.2, 0.2); break; // Parede (Cinza Escuro)
                        case 1:  glColor3f(0.6, 0.4, 0.2); break; // Terra (Marrom)
                        case 2:  glColor3f(0.5, 0.5, 0.5); break; // Pedra (Cinza Claro)
                        case 3:  glColor3f(0.8, 0.8, 0.0); break; // Ouro (Amarelo)
                        default: glColor3f(1.0, 0.0, 1.0); break; // Erro (Rosa)
                    }
                    
                    glutSolidCube(1.0);
                glPopMatrix();

            }
        }
    }
}

bool Map::isWalkable(float x, float z) {
    int gridX = (int)(x + 0.5f);
    int gridZ = (int)(z + 0.5f);

    if (gridX < 0 || gridX >= width || gridZ < 0 || gridZ >= height) {
        return false;
    }

    // Só pode andar se for 0
    return grid[gridX][gridZ].type == 0 || grid[gridX][gridZ].currentLife <= 0;
}

Block* Map::getBlockInFront(float playerX, float playerZ, float playerAngle) {

    // Calculo da posição da frente
    float frontX = playerX + sin(playerAngle);
    float frontZ = playerZ + cos(playerAngle);

    int gridX = (int)(frontX + 0.5f);
    int gridZ = (int)(frontZ + 0.5f);

    if(gridX < 0 || gridX >= width || gridZ < 0 || gridZ >= height) {
        return nullptr;
    }

    Block* bloco = &grid[gridX][gridZ];

    if (bloco->type > 0 || bloco->currentLife >0) {
        return bloco;
    }

    return nullptr;
}

void Map::mineBlock(int x, int z) {
    if (x < 0 || x >= width || z < 0 || z >= height) {
        return;
    }

    Block& bloco = grid[x][z];

    if (bloco.type > 0 && bloco.currentLife > 0) {
        bloco.currentLife--;
        if (bloco.currentLife <= 0) {
            bloco.currentLife = 0;
            bloco.type = 0; // Torna o bloco vazio
        }
    }
}

void Map::addTorch(int x, int z) {
    if (x < 0 || x >= width || z < 0 || z >= height) return;
    
    // Só adiciona tocha em espaço vazio ou onde bloco foi destruído
    if (grid[x][z].type == 0 || grid[x][z].currentLife == 0) {
        torches.push_back(Torch(x, z));
        printf("Torch added at (%d, %d)\n", x, z);
    } else {
        printf("Cannot place torch - block in the way!\n");
    }
}

void Map::drawTorches() {
    for (auto& torch : torches) {
        torch.draw();
    }
}

void Map::setupLights() {
    // Desabilita todas as luzes primeiro
    for (int i = 0; i < 8; i++) {
        glDisable(GL_LIGHT0 + i);
    }
    
    // Limita a 8 tochas (OpenGL padrão suporta GL_LIGHT0 a GL_LIGHT7)
    int maxLights = (torches.size() < 8) ? torches.size() : 8;
    
    for (int i = 0; i < maxLights; i++) {
        torches[i].setupLight(GL_LIGHT0 + i);
    }
}

void Map::clearTorches() {
    torches.clear();
    // Desabilita todas as luzes
    for (int i = 0; i < 8; i++) {
        glDisable(GL_LIGHT0 + i);
    }
}
