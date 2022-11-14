#include <math.h>
#include <GL/glut.h>
#include <stdio.h>

#define WIDTH 500
#define HEIGTH 500
#define ORIGIN_X 700
#define ORIGIN_Y 300

GLfloat anguloVistaAtraccionY = 0;
GLfloat anguloVistaAtraccionX = 0;
GLfloat anguloAtraccion = 0;
GLfloat anguloBrazo = 0;
GLfloat colorCubos[3] = { 1.f,1.f,0.f };

GLboolean InvGiroAtraccion = 1;
GLboolean perspectiva = 0;
GLboolean pararAtraccion = 0;

int submenuColores;
int submenuVelocidades;

int angulo = 20;
int sube = 0;

int velocidadGiro = 1;

void init()
{
    glClearColor(0.2,0.2,0.2,0.2);
    glEnable(GL_DEPTH_TEST);
}

void prisma(float radio, float altura, float lados, float particiones) {
    glPushMatrix();
    glRotatef(-90, 1, 0, 0);

    GLUquadricObj* quadratic;
    quadratic = gluNewQuadric();
    gluCylinder(quadratic, radio, radio, altura, lados, particiones);

    quadratic = gluNewQuadric();
    gluDisk(quadratic, 0, radio, lados, particiones);
    glTranslatef(0, 0, altura);
    quadratic = gluNewQuadric();
    gluDisk(quadratic, 0, radio, lados, particiones);
    glPopMatrix();
}

void cabina(){
    glColor3f(colorCubos[0], colorCubos[1], colorCubos[2]);
    glPushMatrix();
    glRotatef(30.0f, 0.0f, 1.0f, 0.0f);
    glTranslatef(4.5f, 0.0f, 0.0f);
    glutSolidCube(1);
    glPopMatrix();
}

void brazo1(){
    glColor3f(0.61f, 0.0f, 0.0f); //Color Rojo
    glPushMatrix();
    glRotatef(anguloBrazo, 1.0f, 0.0f, 0.0f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, 2.0f, 0.0f);
    glScalef(0.5f, 4.0f, 0.5f); //Alargamos el cubo
    glutSolidCube(1);
    glPopMatrix();
    glPushMatrix();
    glRotatef(-anguloBrazo, 1.0f, 0.0f, 0.0f);
    cabina();
    glPopMatrix();
}

void brazo2(){
    glColor3f(0.61f, 0.0f, 0.0f); //Color Rojo
    glPushMatrix();
    glRotatef(-anguloBrazo, 1.0f, 0.0f, 0.0f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, 2.0f, 0.0f);
    glScalef(0.5f, 4.0f, 0.5f); //Alargamos el cubo
    glutSolidCube(1);
    glPopMatrix();
    glPushMatrix();
    glRotatef(anguloBrazo, 1.0f, 0.0f, 0.0f);
    cabina();
    glPopMatrix();
}

void display(){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); /*Borrado del FrameBuffer*/
    glLoadIdentity();/* Cargar la identidad en la matrix de modificaciones del mundo*/

    /* Lo que haya que pintar ira aqui*/

    ////////////////////////////////////// CILINDRO  ////////////////////////////////////////////////////

    glLoadIdentity();
    glTranslatef(0.0f, -4.0f, -10.0f);
    glRotatef(anguloAtraccion, 0.0f, 1.0f, 0.0f); //Rotar en y
    glRotatef(anguloVistaAtraccionY, 0.0f, 1.0f, 0.0f); //Rotar en y
    glRotatef(anguloVistaAtraccionX, 1.0f, 0.0f, 0.0f); //Rotar en x
    glColor3f(0.61f, 0.61f, 0.61f); //Color Gris
    prisma(4.0f, 1.0f, 50.0f, 1.0f);

    ////////////////////////////////////// CONO  ////////////////////////////////////////////////////

    glTranslatef(0.0f, 1.0f, 0.0f);
    glColor3f(0.0f, 0.0f, 0.5f); //Color Azul
    glPushMatrix();
    glRotatef(-90, 1.0f, 0.0f, 0.0f); //Rotar en x
    glutSolidCone(3.5, 4, 50, 1);
    glPopMatrix();

    ////////////////////////////////////// BRAZO  ////////////////////////////////////////////////////

    glTranslatef(0.0f, 4.0f, 0.0f);
    
    brazo1();
    glRotatef(60.0f, 0.0f, 1.0f, 0.0f);
    brazo2();
    glRotatef(60.0f, 0.0f, 1.0f, 0.0f);
    brazo1();
    glRotatef(60.0f, 0.0f, 1.0f, 0.0f);
    brazo2();
    glRotatef(60.0f, 0.0f, 1.0f, 0.0f);
    brazo1();
    glRotatef(60.0f, 0.0f, 1.0f, 0.0f);
    brazo2();

    glFlush();
    glutSwapBuffers();

    /* Rotacion de la base*/
    if(InvGiroAtraccion == 1) {
            anguloAtraccion += 0.1;
        } else {
            anguloAtraccion -= 0.1;
        }

}

void reshape(int w, int h)
{
    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if (perspectiva)
        gluPerspective(90.0f, (GLfloat)w / (GLfloat)h, 1.0f, 30.0f);
    else
        glOrtho(-10, 10, -10, 10, -18, 18);
    glMatrixMode(GL_MODELVIEW);
}

void idle()
{
    glutPostRedisplay();
}

void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 'p':
    case 'P':
        perspectiva = 1;
        reshape(WIDTH, HEIGTH);
        break;
    case 'o':
    case 'O':
        perspectiva = 0;
        reshape(WIDTH, HEIGTH);
        break;
    case 'r':
    case 'R':
        if (InvGiroAtraccion)
            InvGiroAtraccion = 0;
        else
            InvGiroAtraccion = 1;
        break;
    case 's':
    case 'S':
        if (pararAtraccion)
            pararAtraccion = 0;
        else
            pararAtraccion = 1;
        break;
    case 'q':
    case 'Q':
        //anguloVistaAtraccionY += 1;
        display;
        break;
    case 'a':
    case 'A':
        //anguloVistaAtraccionY -= 1;
        display;
        break;
    }
}

GLboolean altPulsado = false;
GLboolean ratonClickado = false;

void mouseFunc(int boton, int state, int x, int y) {
    if (glutGetModifiers() == GLUT_ACTIVE_ALT && boton == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        altPulsado = true;
    }
    else {
        altPulsado = false;
    }

    if (boton == GLUT_MIDDLE_BUTTON && state == GLUT_DOWN)
        ratonClickado = true;
    else
        ratonClickado = false;
}

void motionFunc(int x, int y) {
    if (altPulsado)
        anguloVistaAtraccionY = (x / 2);

    if (ratonClickado)
        anguloVistaAtraccionX = (y / 2);
}

void giro(int valor) { //Gira la atraccion
    if (pararAtraccion == 0) {
        if(sube == 0) {
            anguloBrazo += valor;
            if(anguloBrazo == angulo){
                sube = 1;
            }
        } else {
            anguloBrazo -= valor;
            if(anguloBrazo == -angulo){
                sube = 0;
            }
        }
        
    }

    glutTimerFunc(25, giro, velocidadGiro);
}

void menu_principal(int id)
{
    switch (id) {
    case 0:
        break;
    case 1:
        exit(-1);
        break;
    }
}

void menu_colores(int id)
{
    switch (id) {
    case 0:
        colorCubos[0] = 1.f;
        colorCubos[1] = 1.f;
        colorCubos[2] = 0.f;
        break;
    case 1:
        colorCubos[0] = 1.f;
        colorCubos[1] = 1.f;
        colorCubos[2] = 1.f;
        break;
    case 2:
        colorCubos[0] = 0.14f;
        colorCubos[1] = 0.15f;
        colorCubos[2] = 0.31f;
        break;
    case 3: 
        colorCubos[0] = 1.0f;
        colorCubos[1] = 0.0f;
        colorCubos[2] = 0.5f;
    }
    display();
}

void menu_angulos(int id)
{
    switch (id) {
    case 0:
        angulo = 45;
        break;
    case 1:
        angulo = 20;
        break;
    case 2:
        angulo = 10;
        break;

    }
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(WIDTH, HEIGTH);
    glutInitWindowPosition(ORIGIN_X, ORIGIN_Y);
    glutCreateWindow("Examen");
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutIdleFunc(idle);
    glutKeyboardFunc(keyboard);

    glutMouseFunc(mouseFunc);
    glutMotionFunc(motionFunc);

    giro(velocidadGiro);

    submenuColores = glutCreateMenu(menu_colores);
    glutAddMenuEntry("Amarillo", 0);
    glutAddMenuEntry("Blanco", 1);
    glutAddMenuEntry("Negro Claro", 2);
    glutAddMenuEntry("Rosa", 3);

    submenuVelocidades = glutCreateMenu(menu_angulos);
    glutAddMenuEntry("Angulo 45", 0);
    glutAddMenuEntry("Angulo 20", 1);
    glutAddMenuEntry("Angulo 10", 2);

    glutCreateMenu(menu_principal);
    glutAddSubMenu("Colores", submenuColores);
    glutAddSubMenu("Angulos", submenuVelocidades);
    glutAddMenuEntry("Salir", 1);
    glutAttachMenu(GLUT_RIGHT_BUTTON);

    glutMainLoop();
    return 0;
}
