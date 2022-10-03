#include <stdio.h>
#include <math.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

GLint ancho=800;
GLint alto=800;

//Angulos de articulación 1 y 2
GLfloat angulos[2][3] = {{0.0f,0.0f,0.0f},{0.0f,0.0f,0.0f}};

/*Control si la articulación 2 está activa,
  se activa con botón 2 y se desactiva con botón 1*/
GLint art2activa = 0;


void reshape(int w, int h)
{
    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0f, (GLfloat)w/(GLfloat)h, 1.0f, 20.0f);
    glMatrixMode(GL_MODELVIEW);

}

void drawCube(void)
{
    glColor3f(1.0f, 0.0f, 0.0f); // Rojo
    glBegin(GL_QUADS);       //cara frontal
    glVertex3f(-0.5f, -0.5f,  0.5f); 
    glVertex3f(0.5f, -0.5f,  0.5f); 
    glVertex3f(0.5f, 0.5f,  0.5f); 
    glVertex3f(-0.5f, 0.5f,  0.5f); 
    glEnd();

    glColor3f(0.0f, 1.0f, 0.0f); // Verde
    glBegin(GL_QUADS);       //cara trasera
    glVertex3f(-0.5f, -0.5f, -0.5f); 
    glVertex3f(0.5f, -0.5f, -0.5f); 
    glVertex3f(0.5f, 0.5f, -0.5f); 
    glVertex3f(-0.5f, 0.5f, -0.5f); 
    glEnd();

    glColor3f(0.0f, 0.0f, 1.0f); // Azul
    glBegin(GL_QUADS);       //cara lateral izq
    glVertex3f(-0.5f,-0.5f, -0.5f); 
    glVertex3f(-0.5f,-0.5f,  0.5f); 
    glVertex3f(-0.5f, 0.5f,  0.5f); 
    glVertex3f(-0.5f, 0.5f, -0.5f); 
    glEnd();

    glColor3f(1.0f, 1.0f, 0.0f); // Amarillo
    glBegin(GL_QUADS);       //cara lateral dcha
    glVertex3f(0.5f, -0.5f,  0.5f);
    glVertex3f(0.5f, -0.5f, -0.5f);
    glVertex3f(0.5f,  0.5f, -0.5f);
    glVertex3f(0.5f,  0.5f,  0.5f);
    glEnd(); 
    
    glColor3f(0.0f, 1.0f, 1.0f); // Cyan
    glBegin(GL_QUADS);       //cara arriba
    glVertex3f(-0.5f, 0.5f,  0.5f);
    glVertex3f(0.5f, 0.5f,  0.5f);
    glVertex3f(0.5f, 0.5f, -0.5f);
    glVertex3f(-0.5f, 0.5f, -0.5f);
    glEnd();
 
    glColor3f(1.0f, 0.0f, 1.0f); // Magenta
    glBegin(GL_QUADS);       //cara abajo
    glVertex3f(0.5f,-0.5f,-0.5f);
    glVertex3f(0.5f,-0.5f,  0.5f);
    glVertex3f(-0.5f,-0.5f,  0.5f);
    glVertex3f(-0.5f,-0.5f, -0.5f);
    glEnd();
}

void display()
{ 
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    //Dibujar primera esfera
    glColor3f(1.0f, 1.0f, 1.0f);
    glTranslatef(0.0f, 0.0f, -10.0f);
    glutWireSphere(0.5f, 8, 8);
    
    //Dibujar primer cubo
    glRotatef(angulos[0][0], 1.0f, 0.0f, 0.0f);
    glRotatef(angulos[0][1], 0.0f, 1.0f, 0.0f);
    glRotatef(angulos[0][2], 0.0f, 0.0f, 1.0f);
    glTranslatef(0.0f, -1.0f, 0.0f);    
    drawCube();

    //Dibujar segunda esfera
    glTranslatef(0.0f, -1.0f, 0.0f); 
    glColor3f(1.0f, 1.0f, 1.0f);
    glutWireSphere(0.5f, 8, 8);
 
    //Dibujar segundo cubo
    glRotatef(angulos[1][0], 1.0f, 0.0f, 0.0f);
    glRotatef(angulos[1][1], 0.0f, 1.0f, 0.0f);
    glRotatef(angulos[1][2], 0.0f, 0.0f, 1.0f);
    glTranslatef(0.0f, -1.0f, 0.0f); 
    drawCube();


    glFlush();
    glutSwapBuffers();
 
}

void init()
{
    glClearColor(0,0,0,0);
    glEnable(GL_DEPTH_TEST);
    ancho = 400;
    alto = 400;
}
 

void idle()
{
    display();
}
 
void keyboard(unsigned char key, int x, int y)
{
    switch(key)
    {
    case 'q':
    case 'Q':
        angulos[art2activa][0]+=1.f;
        break;

    case 'a':
    case 'A':
        angulos[art2activa][0]-=1.f;
        break;

    case 'w':
    case 'W':
        angulos[art2activa][1]+=1.f;
        break;

    case 's':
    case 'S':
        angulos[art2activa][1]-=1.f;
        break;

    case 'e':
    case 'E':
        angulos[art2activa][2]+=1.f;
        break;

    case 'd':
    case 'D':
        angulos[art2activa][2]-=1.f;
        break;

    //Desactivar segunda articulación
    case '1':
        art2activa=0;
        break;

    //Activar segunda articulación
    case '2':
        art2activa=1;
        break;

    case 27:   // escape
      exit(0);
      break;
    }
}
 
int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB| GLUT_DEPTH);
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(ancho, alto);
    glutCreateWindow("Ejercicio3");
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutIdleFunc(idle);
    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}
