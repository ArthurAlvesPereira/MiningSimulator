#include <GL/glut.h>
#include "Player.h"
#include "Map.h"
#include <cmath>

Player player;
Map gameMap;
float cameraAngle = 0.0f;

void init() {
    glClearColor(0.1, 0.1, 0.1, 1.0);
    glEnable(GL_DEPTH_TEST);          // Ativa teste de profundidade

    gameMap.loadFromFile("bin/fase1.txt");

    player.x = 1.0f;
    player.z = 1.0f;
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


    glColor3f(0.15, 0.15, 0.15); 
    glBegin(GL_QUADS);
        glVertex3f(-50, 0, -50);
        glVertex3f(-50, 0,  50);
        glVertex3f( 50, 0,  50);
        glVertex3f( 50, 0, -50);
    glEnd();

    gameMap.draw();
    player.draw();

    glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y) {
    float speed = 0.2f;

    switch(key) {
        case 'w': case 'W': 
            player.move(0, -speed, gameMap); 
            break;
        case 's': case 'S': 
            player.move(0, speed, gameMap); 
            break;
        case 'a': case 'A': 
            player.move(-speed, 0, gameMap); 
            break;
        case 'd': case 'D': 
            player.move(speed, 0, gameMap); 
            break;
        case 'q': case 'Q':
            cameraAngle -= 0.1f;
            break;
        case 'e': case 'E':
            cameraAngle += 0.1f;
            break;
        case 27: // Tecla ESC sai do jogo
            exit(0); 
            break;
    }
    
    // Pede para o GLUT redesenhar a tela na próxima oportunidade
    glutPostRedisplay();
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    float aspect = (float)w / h;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // Projeção Perspectiva: FOV 45 graus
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

    glutMainLoop();
    return 0;
}