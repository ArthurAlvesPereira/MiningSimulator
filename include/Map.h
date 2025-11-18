#ifndef MAP_H
#define MAP_H

#include <GL/glut.h>
#include <vector>
#include <string>

class Map {
    public:
    std::vector<std::vector<int>> grid;

    int width;
    int height;

    Map();

    void loadFromFile(const char* filename);

    void draw();
        bool isWalkable(float x, float z);
};

#endif // MAP_H