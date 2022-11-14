#include <GL/glut.h>
#include <math.h>

#define WIDTH 400
#define HEIGHT 400
#define ORIGIN_X 100
#define ORIGIN_Y 100

GLfloat SPHERE_RADIUS = 0.5f;
GLint SPHERE_SLICES = 20;
GLfloat CUBE_SIZE = 1.0f;

struct CUBE {
  GLfloat ANGLE_X;
  GLfloat ANGLE_Y;
  GLfloat ANGLE_Z;
} CUBE;

int ROT_FLAG = 1;
struct CUBE INNER_CUBE = {0.0f, 0.0f, 0.0f};
struct CUBE OUTER_CUBE = {0.0f, 0.0f, 0.0f};
struct CUBE *ACTIVE_CUBE = &INNER_CUBE;

void init()
{
  glEnable(GL_DEPTH_TEST);
  glClearColor(0,0,0,0);/*Fijar el color por defecto a negro en el formato (RGBA)*/
}

void draw_inner_sphere() {
  glColor3f(1.0f, 0.0f, 1.0f);
  glutWireSphere(SPHERE_RADIUS, SPHERE_SLICES, SPHERE_SLICES);
}

void draw_outer_sphere() {
  glColor3f(1.0f, 0.0f, 1.0f);
  glTranslatef(1.0f, 0, 0);
  glutWireSphere(SPHERE_RADIUS, SPHERE_SLICES, SPHERE_SLICES);
}

void draw_cube(struct CUBE c) {
  glColor3f(1.0f, 0.5f, 0.5f);
  glRotatef(c.ANGLE_X, 1.0f, 0.0f, 0.0f);
  glRotatef(c.ANGLE_Y, 0.0f, 1.0f, 0.0f);
  glRotatef(c.ANGLE_Z, 0.0f, 0.0f, 1.0f);
  glTranslatef(1.0f, 0, 0);
  glutWireCube(CUBE_SIZE);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();/* Cargar la identidad en la matrix de modeficaciones del mundo*/

    glShadeModel(GL_SMOOTH);
    
    draw_inner_sphere();
    draw_cube(INNER_CUBE);
    draw_outer_sphere();
    draw_cube(OUTER_CUBE);

    glutSwapBuffers();/*Forzar el renderizado*/
}

void reshape(int w, int h)
{
    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-4.0, 4.0, -4.0, 4.0, -4.0, 4.0); 
    glMatrixMode(GL_MODELVIEW);
}
/*
W-S rotate inner cube in X
A-D rotate inner cube in Y
Q-E rotate inner cube in Z

m switch object of rotation from inner and outer cube

*/

void keyboard(unsigned char key, int x, int y)
{
    switch(key) {

    case 'Q':
    case 'q':   // rotate cube + degrees in X
      ACTIVE_CUBE->ANGLE_X += 1.0f;
      break;

    case 'A':
    case 'a':  // rotate cube - degrees in X
      ACTIVE_CUBE->ANGLE_X -= 1.0f;
      break;

    case 'W':
    case 'w':  // rotate cube + degrees in Y
      ACTIVE_CUBE->ANGLE_Y += 1.0f;
      break;
      
    case 'S':
    case 's':   // rotate cube - degrees in Y
      ACTIVE_CUBE->ANGLE_Y -= 1.0f;
      
      break;

    case 'E':
    case 'e':  // rotate cube + degrees in Z
      ACTIVE_CUBE->ANGLE_Z += 1.0f;
      break;
      
    case 'D':
    case 'd':  // rotate cube - degrees in Z
      ACTIVE_CUBE->ANGLE_Z -= 1.0f;
      break;

    case 'M':
    case 'm': // switch object of rotation
    if (ACTIVE_CUBE == &INNER_CUBE) {
      ACTIVE_CUBE = &OUTER_CUBE;
    } else {
      ACTIVE_CUBE = &INNER_CUBE;
    }
    break;

    case 27:   // Escape key exits
      exit(0);
      break;
    }
}

void idle()
{
    display();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB| GLUT_DEPTH);
    glutInitWindowSize(WIDTH, HEIGHT);  
    glutInitWindowPosition(ORIGIN_X, ORIGIN_Y); 
    glutCreateWindow("Ej Semana 3"); 
    init();
    glutDisplayFunc(display); 
    glutReshapeFunc(reshape); 
    glutIdleFunc(idle);
    glutKeyboardFunc(keyboard);
    glutMainLoop(); 
    return 0;
}