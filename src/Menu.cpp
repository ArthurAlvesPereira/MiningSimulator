#include "Menu.h"
#include <cstring>

Menu::Menu() {
    isActive = false;
    selectedOption = -1;
    
    // Definir opções do menu
    options.push_back("Voltar para o jogo");
    options.push_back("Reiniciar fase");
    options.push_back("Mudar fase");
    options.push_back("Sair do jogo");

    // Configurações de layout
    buttonWidth = 300.0f;
    buttonHeight = 50.0f;
    startX = 250.0f;
    startY = 380.0f;
    spacing = 70.0f;
    windowWidth = 800;
    windowHeight = 600;
}

void Menu::show() {
    isActive = true;
    selectedOption = -1;
}

void Menu::hide() {
    isActive = false;
}

bool Menu::isShowing() const {
    return isActive;
}

void Menu::selectNextOption() {
    selectedOption = (selectedOption + 1) % options.size();
}

void Menu::selectPreviousOption() {
    selectedOption = (selectedOption - 1 + options.size()) % options.size();
}

int Menu::getSelectedOption() const {
    return selectedOption;
}

void Menu::reset() {
    selectedOption = -1;
}

void Menu::setWindowSize(int width, int height) {
    windowWidth = width;
    windowHeight = height;
    
    // Recalcula posições centralizadas
    startX = (width - buttonWidth) / 2.0f;
    startY = height / 2.0f + 100.0f;
}

bool Menu::isMouseOverButton(int mouseX, int mouseY, int buttonIndex) {
    // Converte coordenadas do mouse (origem top-left) para coordenadas OpenGL (origem bottom-left)
    float openglY = windowHeight - mouseY;
    
    // Calcula a posição Y do botão
    float buttonY = startY - (buttonIndex * spacing);
    
    // Verifica se o mouse está dentro do retângulo do botão
    bool inX = (mouseX >= startX && mouseX <= startX + buttonWidth);
    bool inY = (openglY >= buttonY && openglY <= buttonY + buttonHeight);
    
    return inX && inY;
}

void Menu::handleMouseMove(int x, int y) {
    if (!isActive) return;
    
    // Atualiza o botão selecionado baseado na posição do mouse
    int oldSelection = selectedOption;
    selectedOption = -1;
    
    for (size_t i = 0; i < options.size(); i++) {
        if (isMouseOverButton(x, y, i)) {
            selectedOption = i;
            break;
        }
    }
    
    // Redesenha se a seleção mudou
    if (oldSelection != selectedOption) {
        glutPostRedisplay();
    }
}

void Menu::handleMouseClick(int x, int y) {
    if (!isActive) return;
    
    // Verifica qual botão foi clicado
    for (size_t i = 0; i < options.size(); i++) {
        if (isMouseOverButton(x, y, i)) {
            selectedOption = i;
            glutPostRedisplay();
            return;
        }
    }
}

void Menu::drawText(float x, float y, const char* text) {
    glRasterPos2f(x, y);
    for (int i = 0; text[i] != '\0'; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
    }
}

void Menu::drawButton(float x, float y, float width, float height, const char* text, bool isSelected) {
    // Desenha o retângulo do botão
    if (isSelected) {
        glColor3f(0.3f, 0.5f, 0.8f); // Azul quando hover/selecionado
    } else {
        glColor3f(0.2f, 0.2f, 0.2f); // Cinza escuro
    }
    
    glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x + width, y);
        glVertex2f(x + width, y + height);
        glVertex2f(x, y + height);
    glEnd();
    
    // Desenha a borda
    glColor3f(1.0f, 1.0f, 1.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(x, y);
        glVertex2f(x + width, y);
        glVertex2f(x + width, y + height);
        glVertex2f(x, y + height);
    glEnd();
    
    // Desenha o texto centralizado
    glColor3f(1.0f, 1.0f, 1.0f);
    int textWidth = glutBitmapLength(GLUT_BITMAP_HELVETICA_18, (const unsigned char*)text);
    float textX = x + (width - textWidth) / 2.0f;
    float textY = y + height / 2.0f - 5.0f;
    drawText(textX, textY, text);
}

void Menu::draw() {
    if (!isActive) return;

    // Salva as matrizes atuais
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, windowWidth, 0, windowHeight);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    // Desabilita iluminação e profundidade para UI 2D
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    // Fundo semi-transparente
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.0f, 0.0f, 0.0f, 0.7f);
    glBegin(GL_QUADS);
        glVertex2f(0, 0);
        glVertex2f(windowWidth, 0);
        glVertex2f(windowWidth, windowHeight);
        glVertex2f(0, windowHeight);
    glEnd();
    glDisable(GL_BLEND);

    // Título
    glColor3f(1.0f, 1.0f, 1.0f);
    float titleX = (windowWidth - glutBitmapLength(GLUT_BITMAP_HELVETICA_18, (const unsigned char*)"=== MENU ===")) / 2.0f;
    drawText(titleX, startY + 80, "=== MENU ===");

    // Desenha cada botão verticalmente
    for (size_t i = 0; i < options.size(); i++) {
        float y = startY - (i * spacing);
        drawButton(startX, y, buttonWidth, buttonHeight, 
                   options[i].c_str(), i == (size_t)selectedOption);
    }

    // Instruções
    glColor3f(0.7f, 0.7f, 0.7f);
    const char* instruction = "Clique para selecionar";
    float instrX = (windowWidth - glutBitmapLength(GLUT_BITMAP_HELVETICA_18, (const unsigned char*)instruction)) / 2.0f;
    drawText(instrX, 50, instruction);

    // Restaura as matrizes
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    // Re-habilita iluminação e profundidade
    glEnable(GL_LIGHTING);
    glEnable(GL_DEPTH_TEST);
}
