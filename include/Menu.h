#ifndef MENU_H
#define MENU_H

#include <GL/glut.h>
#include <string>
#include <vector>

class Menu
{
private:
    bool isActive;
    int selectedOption;
    std::vector<std::string> options;

    // Configurações de layout
    float buttonWidth;
    float buttonHeight;
    float startX;
    float startY;
    float spacing;
    int windowWidth;
    int windowHeight;

    void drawText(float x, float y, const char* text);
    void drawButton(float x, float y, float width, float height, const char* text, bool isSelected);
    bool isMouseOverButton(int mouseX, int mouseY, int buttonIndex);

public:
    Menu();
    void show();
    void hide();
    bool isShowing() const;
    void draw();
    void selectNextOption();
    void selectPreviousOption();
    int getSelectedOption() const;
    void reset();
    void handleMouseClick(int x, int y);
    void handleMouseMove(int x, int y);
    void setWindowSize(int width, int height);
};

#endif