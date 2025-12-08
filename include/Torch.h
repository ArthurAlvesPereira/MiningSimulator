#ifndef TORCH_H
#define TORCH_H

#include <GL/glut.h>


struct Torch
{
    int x;
    int z;
    bool isActive;

    Torch(int px = 0, int pz = 0 ) : x(px), z(pz), isActive(true) {}

    void draw() {
        if (!isActive) return;

        glPushMatrix();
            glTranslatef((float)x, 0.0f, (float)z);

            //Base
            glColor3f(0.4f, 0.2f, 0.0f);
            glPushMatrix();
                glTranslatef(0.0f, 0.3f, 0.0f);
                glScalef(0.05f, 0.6f, 0.05f);
                glutSolidCube(1.0);
            glPopMatrix();

            // Chama (topo amarelo/laranja)
            glColor3f(1.0f, 0.8f, 0.0f);
            glPushMatrix();
                glTranslatef(0.0f, 0.7f, 0.0f);
                glutSolidSphere(0.1, 10, 10);
            glPopMatrix();
        glPopMatrix();
    }

    void setupLight(GLenum lightId) {
        if (!isActive) return;

        GLfloat lightPos[] = {(float)x, 1.0f, (float)z, 1.0f};
        GLfloat lightAmbient[] = {0.3f, 0.2f, 0.1f, 1.0f};
        GLfloat lightDiffuse[] = {1.0f, 0.8f, 0.4f, 1.0f};
        GLfloat lightSpecular[] = {1.0f, 0.9f, 0.6f, 1.0f};

        glLightfv(lightId, GL_POSITION, lightPos);
        glLightfv(lightId, GL_AMBIENT, lightAmbient);
        glLightfv(lightId, GL_DIFFUSE, lightDiffuse);
        glLightfv(lightId, GL_SPECULAR, lightSpecular);

        // Atenuação para luz realista
        glLightf(lightId, GL_CONSTANT_ATTENUATION, 1.0f);
        glLightf(lightId, GL_LINEAR_ATTENUATION, 0.3f);
        glLightf(lightId, GL_QUADRATIC_ATTENUATION, 0.1f);

        glEnable(lightId);
    }
};

#endif
