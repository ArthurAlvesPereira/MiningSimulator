#include <GL/glut.h>
#include "Player.h"
#include "Map.h"
#include "Menu.h"
#include "Hotbar.h"
#include <cmath>

Player player;
Map gameMap;
Menu gameMenu;
Hotbar hotbar;
float cameraAngle = 0.0f;
float targetAngle = 0.0f;

void resetGame() {
    gameMap.clearTorches();
    gameMap.loadFromFile("bin/fase1.txt");
    // Não adiciona mais tochas automáticas - player coloca manualmente
    player.x = 1.0f;
    player.z = 1.0f;
    player.angle = 0.0f;
    cameraAngle = 0.0f;
    targetAngle = 0.0f;
    player.isMining = false;
    player.armAngle = 0.0f;
    player.miningState = 0;
    player.targetedBlock = nullptr;
}

void idle() {
    if (gameMenu.isShowing()) {
        return; 
    }

    float diff = targetAngle - cameraAngle;
    if (std::abs(diff) > 0.001f) {
        cameraAngle += diff * 0.1f;
        player.angle = cameraAngle; 
        glutPostRedisplay();
    } else {
        cameraAngle = targetAngle;
        player.angle = cameraAngle; 
    }
    player.updateMining();

    if (player.isMining) {
        glutPostRedisplay();
    }
}

void init() {
    glClearColor(0.1, 0.1, 0.1, 1.0);
    glEnable(GL_DEPTH_TEST);

    glEnable(GL_LIGHTING);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    GLfloat ambientLight[] = {0.2f, 0.2f, 0.2f, 1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambientLight);

    glEnable(GL_NORMALIZE);

    resetGame();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    float camDist = 8.0f;
    float camY = 12.0f;
    float camX = player.x + camDist * sin(cameraAngle);
    float camZ = player.z + camDist * cos(cameraAngle);
    gluLookAt(camX, camY, camZ,
              player.x, 0.0, player.z,
              0.0, 1.0, 0.0);

    gameMap.setupLights();

    glColor3f(0.15, 0.15, 0.15); 
    glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(-50, 0, -50);
        glVertex3f(-50, 0,  50);
        glVertex3f( 50, 0,  50);
        glVertex3f( 50, 0, -50);
    glEnd();

    gameMap.draw();
    gameMap.drawTorches();
    player.draw();

    // Desenha a hotbar por cima
    hotbar.draw();

    if (gameMenu.isShowing()) {
        gameMenu.draw();
    }

    glutSwapBuffers();
}

void processMenuOption(int option) {
    switch(option) {
        case 0: // Voltar para o jogo
            gameMenu.hide();
            gameMenu.reset();
            break;
        case 1: // Reiniciar fase
            resetGame();
            gameMenu.hide();
            gameMenu.reset();
            break;
        case 2: // Mudar fase (não implementado)
            printf("Funcao 'Mudar fase' ainda nao implementada\n");
            break;
        case 3: // Sair do jogo
            exit(0);
            break;
    }
    glutPostRedisplay();
}

void keyboard(unsigned char key, int x, int y) {
    // Se o menu está aberto, ESC fecha
    if (gameMenu.isShowing()) {
        if (key == 27) { // ESC
            gameMenu.hide();
            gameMenu.reset();
            glutPostRedisplay();
        }
        return; // Ignora outras teclas quando menu está aberto
    }

    // Controles normais do jogo
    float speed = 0.2f;
    float s = sin(cameraAngle);
    float c = cos(cameraAngle);    

    switch(key) {
        case 'w': case 'W': 
            player.move(-s * speed, -c * speed, gameMap); 
            break;
        case 's': case 'S': 
            player.move(s * speed, c * speed, gameMap); 
            break;
        case 'a': case 'A':     
            player.move(speed * -c, speed * s, gameMap); 
            break;
        case 'd': case 'D': 
            player.move(speed * c, speed * -s, gameMap); 
            break;
        case 'q': case 'Q':
            targetAngle -= 1.5708f;
            break;
        case 'e': case 'E':
            targetAngle += 1.5708f;
            break;
        case '1': case '2': case '3': case '4': case '5':
            // Seleciona slot da hotbar (1-5)
            hotbar.selectSlot(key - '1');
            player.setEquippedItem(hotbar.getSelectedItem());
            break;
        case 27: // ESC abre o menu
            gameMenu.show();
            glutPostRedisplay();
            break;
    }
    
    player.angle = cameraAngle; 
    glutPostRedisplay();
}

void mouse(int button, int state, int x, int y) {
    // Se o menu está aberto, processa cliques do menu
    if (gameMenu.isShowing()) {
        if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
            gameMenu.handleMouseClick(x, y);
            int option = gameMenu.getSelectedOption();
            if (option >= 0) {
                processMenuOption(option);
            }
        }
        return; // Ignora cliques no jogo quando menu está aberto
    }

    // Cliques normais do jogo
    if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        ItemType currentItem = hotbar.getSelectedItem();
        
        if (currentItem == ITEM_PICKAXE) {
            player.startMining(gameMap);
        } else if (currentItem == ITEM_TORCH) {
            player.placeTorch(gameMap);
        }
    }
}

void mouseMotion(int x, int y) {
    if (gameMenu.isShowing()) {
        gameMenu.handleMouseMove(x, y);
    }
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    float aspect = (float)w / h;

    glViewport(0, 0, w, h);
    
    // Atualiza o tamanho da janela no menu e hotbar
    gameMenu.setWindowSize(w, h);
    hotbar.setWindowSize(w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, aspect, 0.1, 100.0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Mineracao 3D - Loader TXT");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);
    glutPassiveMotionFunc(mouseMotion);
    glutIdleFunc(idle);

    glutMainLoop();
    return 0;
}
