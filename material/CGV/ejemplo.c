#include <stdio.h>
#include <math.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

GLint ancho=300;
GLint alto=300;

GLfloat anguloCuboX =0.0f;
GLfloat anguloCuboY =0.0f;
GLfloat anguloCuboZ = 0.0f;
GLfloat anguloCuboX1 =0.0f;
GLfloat anguloCuboY1 =0.0f;
GLfloat anguloCuboZ1 = 0.0f;
int articulacion;


void reshape(int width, int height)
{
    
    glViewport(0, 0, (GLsizei)width, (GLsizei)height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

   glOrtho(-4.0, 4.0, -4.0, 4.0, -4.0, 4.0);
	

    glMatrixMode(GL_MODELVIEW);
  
}


  




void display()
{ 	
	 
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
   
    glLoadIdentity();
    
    

	glTranslatef(0.0f, 0.0f, -1.4f);
    glColor3f(1.0f, 2.0f, 0.0f); 
    glRotatef(anguloCuboX, 1.0f, 0.0f, 0.0f);
    glRotatef(anguloCuboY, 0.0f, 1.0f, 0.0f);
    glRotatef(anguloCuboZ, 0.0f, 0.0f, 1.0f);
    glutSolidSphere(0.5f, 15, 15);
    
   
	glColor3f(1.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, -1.0f, 0.0f);
	glutSolidCube(1);
	 
	
	glColor3f(1.0f, 0.0f, 1.0f);
    glTranslatef(0.0f, -1.0f, 0.0f);
    glRotatef(anguloCuboX1, 1.0f, 0.0f, 0.0f);
    glRotatef(anguloCuboY1, 0.0f, 1.0f, 0.0f);
    glRotatef(anguloCuboZ1, 0.0f, 0.0f, 1.0f);
    glutWireSphere(0.5f, 15, 15);
   
    glColor3f(0.0f, 1.0f, 1.0f);
    glTranslatef(0.0f, -1.0f, 0.0f);
	glutSolidCube(1);
	 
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
	if (articulacion==0)
			anguloCuboX++;
		else
		anguloCuboX1++;
      //reshape(ancho,alto);
      break;
    case 'a':
	if (articulacion==0)
			anguloCuboX--;
		else
		anguloCuboX1--;
      //reshape(ancho,alto);
      break;
    case 'w':
	if (articulacion==0)
			anguloCuboY++;
		else
		anguloCuboY1++;
      //reshape(ancho,alto);
      break;
    case 's':
	if (articulacion==0)
			anguloCuboY--;
		else
		anguloCuboY1--;
      //reshape(ancho,alto);
      break;
    case 'e':
		if (articulacion==0)
			anguloCuboZ++;
		else
		anguloCuboZ1++;
      //reshape(ancho,alto);
      break;
    case 'd':
	if (articulacion==0)
			anguloCuboZ--;
		else
		anguloCuboZ1--;
      //reshape(ancho,alto);
      break;
      
    case 'r':
		if (articulacion==0)
			articulacion=1;
		else
			articulacion=0;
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
    glutCreateWindow("Cubo");
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutIdleFunc(idle);
    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}
