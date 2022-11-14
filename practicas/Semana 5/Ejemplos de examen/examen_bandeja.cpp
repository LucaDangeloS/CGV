#include <math.h>
#include <GL/glut.h>
#include <stdio.h>

#define WIDTH 500
#define HEIGTH 500
#define ORIGIN_X 50
#define ORIGIN_Y 50


GLfloat anguloAtraccionBase = 0;        
GLfloat anguloVistaAtraccionX = 0;      GLfloat anguloVistaAtraccionY = 0;
GLfloat anguloBrazoAtraccion = 180;
GLfloat anguloCuboGris = 90;
GLfloat colorCubos[3] = { 1.f,1.f,0.f };

GLboolean isSolid = 1;
GLboolean InvGiroAtraccion = 1;
GLboolean perspectiva = 0;
GLboolean pararAtraccion = 0;

int submenuColores;
int submenuVelocidades;

int velocidad = 1;
int velocidadGiro = 1;

void init()
{   /*Fijar el color por defecto a negro en el formato (RGBA) BORRAR COMENT*/
    glClearColor(0, 0, 0, 0);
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

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); /*Borrado del FrameBuffer*/
    glLoadIdentity();/* Cargar la identidad en la matrix de modificaciones del mundo*/

    /* Lo que haya que pintar ira aqu�*/

    /*
    glRotatef(angulo, 1.0f, 0.0f, 0.0f); //Rotar en x
    glRotatef(angulo, 0.0f, 1.0f, 0.0f); //Rotar en y
    glRotatef(angulo, 0.0f, 0.0f, 1.0f); //Rotar en z
    */
    ////////////////////////////////////// CILINDRO GRIS //////////

    glLoadIdentity();
    glTranslatef(0.0f, -4.0f, -8.0f);
    glRotatef(anguloVistaAtraccionY, 0.0f, 1.0f, 0.0f); //Rotar en y
    glRotatef(anguloVistaAtraccionX, 1.0f, 0.0f, 0.0f); //Rotar en x
    glColor3f(0.61f, 0.61f, 0.61f); //Color Gris
    prisma(2.0f, 1.0f, 50.0f, 1.0f);

    ////////////////////////////////////// CONO AZUL /////////////////////////////

    glTranslatef(0.0f, 1.0f, 0.0f);
    glColor3f(0.0f, 0.0f, 0.5f); //Color Azul
    glPushMatrix();
    glRotatef(-90, 1.0f, 0.0f, 0.0f); //Rotar en x
    glutSolidCone(1, 4, 50, 1);
    glPopMatrix();

    ////////////////////////////////////// BRAZO ROJO ////////////////////////


    glTranslatef(0.0f, 4.0f, 0.0f);
    glColor3f(0.61f, 0.0f, 0.0f); //Color Rojo
    glRotatef(anguloBrazoAtraccion, 0.0f, 0.0f, 1.0f); //Rotar en z
    glTranslatef(0.0f, 2.0f, 0.0f);
    glPushMatrix();
    glScalef(0.5f, 4.0f, 0.5f); //Alargamos el cubo
    glutSolidCube(1);
    glPopMatrix();

    ////////////////////////////////////// CUBO GRIS ////////////////////

    glTranslatef(0.0f, 1.75f, 1.0f);
    glColor3f(0.0f, 1.0f, 0.0f); //Color verde
    glRotatef(anguloCuboGris, 0.0f, 0.0f, 1.0f); //Rotar en z
    glPushMatrix();
        glScalef(0.5f, 2.0f, 2.0f); //Aplanamos el cubo
        glutSolidCube(1);
    glPopMatrix();

    ////////////////////////////////////// CUBOS AMARILLOS ///////////////

    glRotatef(90, 1.0f, 0.0f, 0.0f);
    glRotatef(-90, 0.0f, 0.0f, 1.0f);
    //glColor3f(1.0f, 0.823f, 0.0f); //Color Amarillo
    glColor3f(colorCubos[0], colorCubos[1], colorCubos[2]);
    glTranslatef(-0.5f, -0.5f, 0.75f);
    glutSolidCube(0.5); //PRIMER CUBO

    glTranslatef(1.0f, 0.0f, 0.0f);
    glutSolidCube(0.5f); //SEGUNDO CUBO

    glTranslatef(0.0f, 0.0f, -1.5f);
    glutSolidCube(0.5f); //TERCER CUBO

    glTranslatef(-1.0f, 0.0f, 0.0f);
    glutSolidCube(0.5f); //CUARTO CUBO    


    glFlush();
    glutSwapBuffers();
}

void reshape(int w, int h)
{
    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if (perspectiva)
        gluPerspective(130.0f, (GLfloat)w / (GLfloat)h, 1.0f, 30.0f);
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
        anguloVistaAtraccionY += 1;
        display;
        break;
    case 'a':
    case 'A':
        anguloVistaAtraccionY -= 1;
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

void giroBrazo(int valor) { //Gira el brazo de la atraccion
    if (pararAtraccion == 0) {
        if (((int)anguloBrazoAtraccion%360 > 180) && ((int)anguloBrazoAtraccion % 360 < 360)) {
            anguloBrazoAtraccion += valor;
            anguloCuboGris -= valor;
        }
        else {
            anguloBrazoAtraccion += 2*valor;
            anguloCuboGris -= 2*valor;
        }
    }

    glutTimerFunc(25, giroBrazo, velocidadGiro);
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

void menu_velocidades(int id)
{
    switch (id) {
    case 0:
        velocidadGiro = 1;
        break;
    case 1:
        velocidadGiro = 2;
        break;
    case 2:
        velocidadGiro = 3;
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

    giroBrazo(velocidadGiro);

    submenuColores = glutCreateMenu(menu_colores);
    glutAddMenuEntry("Amarillo", 0);
    glutAddMenuEntry("Blanco", 1);
    glutAddMenuEntry("Negro Claro", 2);
    glutAddMenuEntry("Rosa", 3);

    submenuVelocidades = glutCreateMenu(menu_velocidades);
    glutAddMenuEntry("Velocidad 1", 0);
    glutAddMenuEntry("Velocidad 2", 1);
    glutAddMenuEntry("Velocidad 3", 2);

    glutCreateMenu(menu_principal);
    glutAddSubMenu("Menu Colores", submenuColores);
    glutAddSubMenu("Menu velocidad", submenuVelocidades);
    glutAddMenuEntry("Salir", 1);
    glutAttachMenu(GLUT_RIGHT_BUTTON);

    glutMainLoop();
    return 0;
}