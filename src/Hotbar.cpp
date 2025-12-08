#include "Hotbar.h"
#include <cstring>

Hotbar::Hotbar() {
    selectedSlot = 0;
    
    // Inicializa os slots
    slots[0] = ITEM_PICKAXE;
    slots[1] = ITEM_TORCH;
    slots[2] = ITEM_EMPTY;
    slots[3] = ITEM_EMPTY;
    slots[4] = ITEM_EMPTY;
    
    windowWidth = 800;
    windowHeight = 600;
    slotSize = 50.0f;
    slotSpacing = 10.0f;
    hotbarY = 20.0f;
}

void Hotbar::setWindowSize(int width, int height) {
    windowWidth = width;
    windowHeight = height;
}

void Hotbar::selectSlot(int slot) {
    if (slot >= 0 && slot < 5) {
        selectedSlot = slot;
    }
}

void Hotbar::selectNext() {
    selectedSlot = (selectedSlot + 1) % 5;
}

void Hotbar::selectPrevious() {
    selectedSlot = (selectedSlot - 1 + 5) % 5;
}

int Hotbar::getSelectedSlot() const {
    return selectedSlot;
}

ItemType Hotbar::getSelectedItem() const {
    return slots[selectedSlot];
}

void Hotbar::drawItem(float x, float y, ItemType item) {
    float itemSize = slotSize * 0.6f;
    float centerX = x + slotSize / 2.0f;
    float centerY = y + slotSize / 2.0f;
    
    switch(item) {
        case ITEM_PICKAXE:
            // Desenha picareta (forma simplificada)
            glColor3f(0.6f, 0.3f, 0.1f); // Cabo marrom
            glBegin(GL_QUADS);
                glVertex2f(centerX - 3, centerY - itemSize/2);
                glVertex2f(centerX + 3, centerY - itemSize/2);
                glVertex2f(centerX + 3, centerY + itemSize/4);
                glVertex2f(centerX - 3, centerY + itemSize/4);
            glEnd();
            
            // Cabeça da picareta (cinza)
            glColor3f(0.5f, 0.5f, 0.5f);
            glBegin(GL_TRIANGLES);
                glVertex2f(centerX, centerY + itemSize/2);
                glVertex2f(centerX - itemSize/3, centerY + itemSize/4);
                glVertex2f(centerX + itemSize/3, centerY + itemSize/4);
            glEnd();
            break;
            
        case ITEM_TORCH:
            // Desenha tocha
            glColor3f(0.4f, 0.2f, 0.0f); // Cabo marrom
            glBegin(GL_QUADS);
                glVertex2f(centerX - 2, centerY - itemSize/2);
                glVertex2f(centerX + 2, centerY - itemSize/2);
                glVertex2f(centerX + 2, centerY + itemSize/4);
                glVertex2f(centerX - 2, centerY + itemSize/4);
            glEnd();
            
            // Chama (amarelo/laranja)
            glColor3f(1.0f, 0.8f, 0.0f);
            glBegin(GL_TRIANGLES);
                glVertex2f(centerX, centerY + itemSize/2);
                glVertex2f(centerX - 6, centerY + itemSize/4);
                glVertex2f(centerX + 6, centerY + itemSize/4);
            glEnd();
            break;
            
        case ITEM_EMPTY:
            // Não desenha nada
            break;
    }
}

void Hotbar::drawSlot(float x, float y, int slotIndex, bool isSelected) {
    // Fundo do slot
    if (isSelected) {
        glColor3f(0.4f, 0.6f, 0.9f); // Azul quando selecionado
    } else {
        glColor3f(0.2f, 0.2f, 0.2f); // Cinza escuro
    }
    
    glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x + slotSize, y);
        glVertex2f(x + slotSize, y + slotSize);
        glVertex2f(x, y + slotSize);
    glEnd();
    
    // Borda do slot
    glColor3f(1.0f, 1.0f, 1.0f);
    glLineWidth(isSelected ? 3.0f : 2.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(x, y);
        glVertex2f(x + slotSize, y);
        glVertex2f(x + slotSize, y + slotSize);
        glVertex2f(x, y + slotSize);
    glEnd();
    
    // Desenha o item no slot
    drawItem(x, y, slots[slotIndex]);
    
    // Número do slot (1-5)
    glColor3f(1.0f, 1.0f, 1.0f);
    char slotNum[2];
    slotNum[0] = '1' + slotIndex;
    slotNum[1] = '\0';
    glRasterPos2f(x + 5, y + slotSize - 10);
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, slotNum[0]);
}

void Hotbar::draw() {
    // Salva as matrizes atuais
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, windowWidth, 0, windowHeight);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    // Desabilita iluminação e profundidade para UI 2D
    GLboolean lightingEnabled = glIsEnabled(GL_LIGHTING);
    GLboolean depthEnabled = glIsEnabled(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    // Calcula posição centralizada da hotbar
    float totalWidth = (slotSize * 5) + (slotSpacing * 4);
    float startX = (windowWidth - totalWidth) / 2.0f;

    // Desenha cada slot
    for (int i = 0; i < 5; i++) {
        float x = startX + (i * (slotSize + slotSpacing));
        drawSlot(x, hotbarY, i, i == selectedSlot);
    }

    // Restaura as matrizes
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    // Re-habilita iluminação e profundidade se estavam habilitados
    if (lightingEnabled) glEnable(GL_LIGHTING);
    if (depthEnabled) glEnable(GL_DEPTH_TEST);
}
