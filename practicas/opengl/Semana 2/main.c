#include <GL/glut.h>
#include <math.h>
#define WIDTH 400
#define HEIGHT 400
#define ORIGIN_X 100
#define ORIGIN_Y 100

void init()
{
    glClearColor(0,0,0,0);/*Fijar el color por defecto a negro en el formato (RGBA)*/
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();/* Cargar la identidad en la matrix de modeficaciones del mundo*/

    // glShadeModel(GL_SMOOTH);
    // glutWireTorus(0.25f, 0.5f, 120, 120);
    
    glColor3f(1.0f, 1.0f, 1.0f);
    /* White Triangle */
    glBegin(GL_TRIANGLES);
      glVertex3f(-1.0f ,-1.0f ,-1.0f ); //V1
      glVertex3f(1.0f ,-1.0f , -1.0f ); //V2
      glVertex3f(0.0f ,1.0f , -1.0f ); //V3
    glEnd();

    glColor3f(1.0f, 0.0f, 0.0f);
    glPointSize(5.0f); // Increase the point size to see the points easier
    /* Red Dots */
    glBegin(GL_POINTS);
      glVertex3f(0.0f, 0.0f, -2.0f); //Point inside the triangle
      glVertex3f(2.0f, 1.0f, -2.0f); //Point outside the triangle
    glEnd();

    glutSwapBuffers();/*Forzar el renderizado*/
}

void reshape(int w, int h)
{
    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-2.0, 4.0, -2.0, 4.0, -2.0, 4.0); 
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glEnable(GL_DEPTH_TEST);
    glutInitDisplayMode(GLUT_DOUBLE |GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(WIDTH, HEIGHT);  
    glutInitWindowPosition(ORIGIN_X, ORIGIN_Y); 
    glutCreateWindow("Hola Mundo"); 
    init();
    glutDisplayFunc(display); 
    glutReshapeFunc(reshape); 
    glutMainLoop(); 
    return 0;
}