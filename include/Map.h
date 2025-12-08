#ifndef MAP_H
#define MAP_H

#include <GL/glut.h>
#include <vector>
#include <string>
#include "Torch.h"

struct Block{
    int type;
    int maxLife;
    int currentLife;
};

class Map {
    public:
    int width, height;
    std::vector<std::vector<Block>> grid;


    Map();
    void loadFromFile(const char* filename);
    void draw();
    bool isWalkable(float x, float z);
    void mineBlock(int x, int z);
    Block* getBlockInFront(float playerX, float playerZ, float playerAngle);

    std::vector<Torch> torches;
    void addTorch(int x, int z);
    void drawTorches();
    void setupLights();
    void clearTorches();
};

#endif // MAP_H