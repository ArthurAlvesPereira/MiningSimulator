#include <GL/glut.h>
#include "Player.h" // Inclui nosso novo arquivo

// Instância global do jogador
Player player;

void init() {
    glClearColor(0.1, 0.1, 0.1, 1.0);
    glEnable(GL_DEPTH_TEST);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Câmera seguindo o jogador!
    // O olho da câmera fica movido +10 em Z e +15 em Y em relação ao jogador
    gluLookAt(player.x, 15.0, player.z + 10.0,  
              player.x, 0.0,  player.z,   
              0.0, 1.0, 0.0);

    // Desenha o chão xadrez
    int size = 2; // tamanho de cada quadrado
    for (int x = -50; x < 50; x += size) {
        for (int z = -50; z < 50; z += size) {
            // Alterna cor entre verde e branco
            if (((x / size) + (z / size)) % 2 == 0)
                glColor3f(0.2, 0.5, 0.2); // Verde
            else
                glColor3f(1.0, 1.0, 1.0); // Branco
            glBegin(GL_QUADS);
                glVertex3f(x, 0, z);
                glVertex3f(x + size, 0, z);
                glVertex3f(x + size, 0, z + size);
                glVertex3f(x, 0, z + size);
            glEnd();
        }
    }

    // Desenha o jogador
    player.draw();

    glutSwapBuffers();
}

// Função para teclas normais (WASD)
void keyboard(unsigned char key, int x, int y) {
    float speed = 0.5f;

    switch(key) {
        case 'w':
        case 'W':
            player.move(0, -speed); // Z negativo é "pra frente" na tela
            break;
        case 's':
        case 'S':
            player.move(0, speed);
            break;
        case 'a':
        case 'A':
            player.move(-speed, 0);
            break;
        case 'd':
        case 'D':
            player.move(speed, 0);
            break;
        case 27: // Esc para sair
            exit(0);
            break;
    }
    glutPostRedisplay(); // Pede para redesenhar a tela com a nova posição
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    float aspect = (float)w / h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, aspect, 0.1, 100.0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Mineracao 3D - Player");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard); // Registra a função de teclado

    glutMainLoop();
    return 0;
}