#ifndef HOTBAR_H
#define HOTBAR_H

#include <GL/glut.h>
#include <string>

enum ItemType {
    ITEM_PICKAXE = 0,
    ITEM_TORCH = 1,
    ITEM_EMPTY = 2
};

class Hotbar {
private:
    int selectedSlot;
    ItemType slots[5];
    
    int windowWidth;
    int windowHeight;
    
    float slotSize;
    float slotSpacing;
    float hotbarY;
    
    void drawSlot(float x, float y, int slotIndex, bool isSelected);
    void drawItem(float x, float y, ItemType item);

public:
    Hotbar();
    void draw();
    void selectSlot(int slot);
    void selectNext();
    void selectPrevious();
    int getSelectedSlot() const;
    ItemType getSelectedItem() const;
    void setWindowSize(int width, int height);
};

#endif
