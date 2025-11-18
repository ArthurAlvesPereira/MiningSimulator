#include "Map.h"
#include <fstream>
#include <iostream>

Map::Map() {
    width = 0;
    height = 0;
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
            file >> grid[x][z];
        }
    }

    file.close();
    printf("Map loaded from file: %s\nSize: %dx%d\n", filename, width, height);

}

void Map::draw() {
    for(int x=0; x<width; x++) {
        for(int z=0; z<height; z++) {
            
            int tipo = grid[x][z];

            if(tipo != 0) { // Se não for vazio
                glPushMatrix();
                    glTranslatef(x, 0.5, z);
                    
                    // --- CORES PROVISÓRIAS ---
                    switch(tipo) {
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
    return grid[gridX][gridZ] == 0;
}

