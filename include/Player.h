#ifndef PLAYER_H
#define PLAYER_H

#include <GL/glut.h>
#include "Map.h"
#include "Hotbar.h"

class Player {
public:
    float x, z;
    float angle;

    bool isMining;
    float armAngle;
    int miningState; // 0 = parado 1 = subindo 2 = descendo

    Block* targetedBlock;
    ItemType equippedItem;

    Player();

    void draw();
    
    void move(float dx, float dz, Map &map); 

    void startMining(Map &map);
    void updateMining();
    void setEquippedItem(ItemType item);
    void placeTorch(Map &map);
};

#endif