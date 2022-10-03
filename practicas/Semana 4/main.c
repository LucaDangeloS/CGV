#include <GL/glut.h>
#include <math.h>

#define WIDTH 400
#define HEIGHT 400
#define ORIGIN_X 100
#define ORIGIN_Y 100
#define CUBE_SIZE 1.0f
#define DEFAULT_LIMB {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}}
#define NUM_LIMBS 4

// Structs
struct SPHERE {
  GLfloat RADIUS;
  GLint SLICES;
} SPHERE = {
  0.35f, 20
};

struct CUBE {
  GLfloat ANGLE_X;
  GLfloat ANGLE_Y;
  GLfloat ANGLE_Z;
} CUBE = {
  0.0f, 0.0f, 0.0f
};

struct LIMB {
  struct CUBE INNER_CUBE;
  struct CUBE OUTER_CUBE;
};

// Variables
int AUTO_ROTATE_LEGS = 0;
GLfloat SPEED = 1.0f;
int FILL = 1;

// Limb array
struct LIMB Limbs[NUM_LIMBS] = {
  DEFAULT_LIMB, DEFAULT_LIMB, DEFAULT_LIMB, DEFAULT_LIMB
};

// The limbs, left arm, right arm, left leg, right leg
GLfloat LIMB_POSITIONS[][NUM_LIMBS] = {{1.5f, 2.0f}, {-1.5f, 2.0f}, {0.75f, 0.0f}, {-0.75f, 0.0f}};

// Auto Rotation
int AUTO_ROTATION_LIMBS_POS[] = {NUM_LIMBS-1, NUM_LIMBS}; // Rotate the two last limbs, that is, the legs
int AUTO_ROTATION_N = sizeof(AUTO_ROTATION_LIMBS_POS) / sizeof(int); // Number of limbs to rotate

// Active limb and joint pointers
struct CUBE *ACTIVE_JOINT = &Limbs[0].INNER_CUBE;
struct LIMB *ACTIVE_LIMB = &Limbs[0];

void menu_1 (int id) {
  switch(id) {
    case 0: //  Wired polygons
      FILL = 0;
      break;
    case 1: // Filled polygons
      FILL = 1;
      break;
    case 2: // Toggle auto rotate
      AUTO_ROTATE_LEGS = !AUTO_ROTATE_LEGS;
      break;
  }
}

void speed_menu (int id) {
  switch(id) {
    case 0:
      SPEED = 1.0f;
      break;
    case 1:
      SPEED = 2.0f;
      break;
    case 2:
      SPEED = 4.0f;
      break;
    case 3:
      SPEED = 8.0f;
      break; 
  }
}

void init()
{
  glEnable(GL_DEPTH_TEST);
  glClearColor(0,0,0,0); /*Fijar el color por defecto a negro en el formato (RGBA)*/

  int submenu_1 = glutCreateMenu(menu_1);
  glutAddMenuEntry("Wired", 0);
  glutAddMenuEntry("Solid", 1);

  int submenu_2 = glutCreateMenu(speed_menu);
  glutAddMenuEntry("x1", 0);
  glutAddMenuEntry("x2", 1);
  glutAddMenuEntry("x4", 2);
  glutAddMenuEntry("x8", 3);

  glutCreateMenu(menu_1);
  glutAddSubMenu("Visual", submenu_1);
  glutAddSubMenu("Speed", submenu_2);
  glutAddMenuEntry("Auto rotate on/off", 2);
  glutAttachMenu(GLUT_LEFT_BUTTON);
}

void drawSphere() {
  glColor3f(0.5f, 0.3f, 1.0f);
  glTranslatef(0, -CUBE_SIZE, 0);
  if (FILL)
    glutSolidSphere(SPHERE.RADIUS, SPHERE.SLICES, SPHERE.SLICES);
  else
    glutWireSphere(SPHERE.RADIUS, SPHERE.SLICES, SPHERE.SLICES);
}

void drawCube(struct CUBE c) {
  glColor3f(0.68f, 0.0f, 0.73f);
  glRotatef(c.ANGLE_X, 1.0f, 0.0f, 0.0f);
  glRotatef(c.ANGLE_Y, 0.0f, 1.0f, 0.0f);
  glRotatef(c.ANGLE_Z, 0.0f, 0.0f, 1.0f);
  glTranslatef(0, -1.0f, 0);
  glPushMatrix();
  glScalef(0.5f, 1.4f,  0.5f);
  if (FILL)
    glutSolidCube(CUBE_SIZE);
  else
    glutWireCube(CUBE_SIZE);
  glPopMatrix();
}

void drawLimb(struct LIMB limb, GLfloat *limb_pos) {
  glTranslatef(limb_pos[0], limb_pos[1], 0.0f);
  drawSphere();
  drawCube(limb.INNER_CUBE);
  drawSphere();
  drawCube(limb.OUTER_CUBE);
}

void display()
{
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glShadeModel(GL_SMOOTH);
  
  for (int i = 0; i < NUM_LIMBS; i++) {
    glLoadIdentity();
    drawLimb(Limbs[i], LIMB_POSITIONS[i]);
  }

  // for (int i = 0; i < AUTO_ROTATION_N; i++) {
  //   Limbs[AUTO_ROTATION_LIMBS_POS[i]].INNER_CUBE.ANGLE_Y += SPEED;
  // }

  glFlush();
  glutSwapBuffers(); /*Forzar el renderizado*/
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
CONTROLS:

W-S rotate joint in X
A-D rotate joint in Y
Q-E rotate joint in Z

L - switch the active limb
C - switch the active joint of the limb
*/

void keyboard(unsigned char key, int x, int y)
{
  switch(key) {

    case 'Q':
    case 'q':   // Rotate limb + degrees in X
      ACTIVE_JOINT->ANGLE_X += SPEED;
      break;

    case 'A':
    case 'a':  // Rotate limb - degrees in X
      ACTIVE_JOINT->ANGLE_X -= SPEED;
      break;

    case 'W':
    case 'w':  // Rotate limb + degrees in Y
      ACTIVE_JOINT->ANGLE_Y += SPEED;
      break;
      
    case 'S':
    case 's':   // Rotate limb - degrees in Y
      ACTIVE_JOINT->ANGLE_Y -= SPEED;
      
      break;

    case 'E':
    case 'e':  // Rotate limb + degrees in Z
      ACTIVE_JOINT->ANGLE_Z += SPEED;
      break;
      
    case 'D':
    case 'd':  // Rotate limb - degrees in Z
      ACTIVE_JOINT->ANGLE_Z -= SPEED;
      break;

    case 'L':
    case 'l': // Switch active limb
    if (ACTIVE_LIMB == &Limbs[NUM_LIMBS-1]) {
      ACTIVE_LIMB = &Limbs[0];
    } else {
      ACTIVE_LIMB++;
    }

    case 'C':
    case 'c': // Switch cube of rotation within the limb
    if (ACTIVE_JOINT == &ACTIVE_LIMB->INNER_CUBE) {
      ACTIVE_JOINT = &ACTIVE_LIMB->OUTER_CUBE;
    } else {
      ACTIVE_JOINT = &ACTIVE_LIMB->INNER_CUBE;
    }
    break;

    case 27:   // Escape key exits
      exit(0);
      break;
  }
}

void timerRotation(int value) {
	if (AUTO_ROTATE_LEGS) {
    AUTO_ROTATE_LEGS += value;
    AUTO_ROTATE_LEGS = AUTO_ROTATE_LEGS % 360;
  }
  glutTimerFunc(10, timerRotation, value); 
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
    glutCreateWindow("Ej Semana 4"); 
    init();
    glutDisplayFunc(display); 
    glutReshapeFunc(reshape); 
    glutIdleFunc(idle);
    glutTimerFunc(10, timerRotation, 1);
    glutKeyboardFunc(keyboard);
    glutMainLoop(); 
    return 0;
}