#include <stdio.h>
#include <math.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

GLint ancho=500;
GLint alto=500;

GLfloat angulo[8][3] = {{0.0f,0.0f,0.0f},{0.0f,0.0f,0.0f},{0.0f,0.0f,0.0f},{0.0f,0.0f,0.0f},{0.0f,0.0f,0.0f},{0.0f,0.0f,0.0f},{0.0f,0.0f,0.0f},{0.0f,0.0f,0.0f}};
int relleno, velocidad_automatica, velocidad_automaticac, velocidad_automaticac1, perspectiva =0;
int articulacion;
int velocidad = 1;
int valor_velocidad;
int value1 = 1;
int value2 = 1;
int velocidad_automaticac2 = 45;

void reshape(int width, int height)
{

    glViewport(0, 0, (GLsizei)width, (GLsizei)height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

	glOrtho(-4.0, 4.0, -4.0, 4.0, -4.0, 10);

	
    glMatrixMode(GL_MODELVIEW);

}
void timerRotation(int value) {

	if (velocidad_automaticac1 >= 45)
		value1=-1;
	else if (velocidad_automaticac1 <= 0)
		value1=1;
	velocidad_automaticac1 += value1;
	
	if (velocidad_automaticac2 >= 45)
		value2=-1;
	else if (velocidad_automaticac2 <= 0)
		value2=1;
	velocidad_automaticac2 += value2;
	
	if (velocidad_automaticac == 0)
		velocidad_automatica += value;
    else
		velocidad_automatica -= value;
    velocidad_automatica = velocidad_automatica % 360;
    glutTimerFunc(10, timerRotation, value); 
}

void drawFilledCircle(GLfloat x, GLfloat y, GLfloat z, GLfloat radius){
	int i;
	int triangleAmount = 50; //# of triangles used to draw circle
	
	//GLfloat radius = 0.8f; //radius
	GLfloat twicePi = 2.0f * 3.14f	;
	//glBegin(GL_POLYGON);

		glBegin(GL_TRIANGLE_FAN);
			glVertex3f(x, y,z); // center of circle
			for(i = 0; i <= triangleAmount;i++) { 
				glVertex3f(
						x + (radius * cos(i *  twicePi / triangleAmount)), 
					y ,
					z+ (radius * sin(i * twicePi / triangleAmount))
				);
			}
		glEnd();

}

void brazos(float x, float y,float z, float cx, float cy,float cz, int n){
	
    glColor3f(1.0f, 0.0f, 1.0f);
	glTranslatef(0.0f, 2.0f, 0.0f);
	glRotatef(velocidad_automatica, 0.0f, 1.0f, 0.0f);
	 switch(n)
    {
  
   
	case 0:
			glRotatef(velocidad_automaticac1, 1.0f, 0.0f, 0.0f);
      break;
     
    case 4:
			glRotatef(-velocidad_automaticac1, 1.0f, 0.0f, 0.0f);
      break;
    case 5:
			glRotatef(-velocidad_automaticac1, 1.0f, 0.0f, 0.0f);
      break;
    case 1:
			glRotatef(velocidad_automaticac2, 1.0f, 0.0f, 0.0f);
      break;
     
    case 2:
			glRotatef(velocidad_automaticac2, 1.0f, 0.0f, 0.0f);
      break;
    case 3:
			glRotatef(-velocidad_automaticac2, 1.0f, 0.0f, 0.0f);
      break;
  }
	//glRotatef(velocidad_automaticac, 1.0f, 0.0f, 0.0f);
    glutSolidSphere(0.5f, 0, 0);
    
    glPushMatrix();
	glColor3f(1.0f, 1.0f, 1.0f);
	glTranslatef(x, y, z);
	
	glScalef(0.5f,  0.5f,  3.0f);
	glutSolidCube(1);
	glPopMatrix();
	glColor3f(0.5f, 0.0f, 1.0f);
	glTranslatef(cx, cy, cz);
	
	//glScalef(0.5f,  0.5f,  1.5f);
	glutSolidCube(0.75);
	
	
	
	}

void display()
{ 	
	 
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
   
    glLoadIdentity();
    
  //glRotatef(40, 1.0f, 0.0f, 0.0f);
   
    glTranslatef(0.0f, 0.0f, 0.0f);
	glRotatef(90, 1.0f, 0.0f, 0.0f);
    glColor3f(0.7f, 0.7f, 0.0f);
    glPushMatrix();
    glScalef(3.0f,  1.0f,  1.0f);
	GLUquadricObj *quadratic; 
	quadratic = gluNewQuadric(); 
    gluCylinder(quadratic,1.0f,1.0f,1.0f,32,32);
    glRotatef(90, -1.0f, 0.0f, 0.0f);
    glColor3f(0.7f, 0.7f, 0.7f);
    glTranslatef(0.0f, -0.5f, 0.0f);
    drawFilledCircle(0.0f,0.5f,0.0f, 1.0f );
    
    glColor3f(0.0f, 0.7f, 0.0f);
    glTranslatef(0.0f, 1.0f, 0.0f);
    drawFilledCircle(0.0f,-0.5f,0.0f, 1.0f );
	glPopMatrix();
	
	glPushMatrix();
	glScalef(3.0f,  1.0f,  1.0f);
	glTranslatef(0.0f, 0.0f, 0.0f);
	glColor3f(0.5f, 0.8f, 0.0f);
	glutSolidCone(1.0f, -2.0f, 30, 30);
	glPopMatrix();
	
	glLoadIdentity();
	brazos(0.0, 0.0 , 1.66, 0.0f, 0.0f, 3.4f,0);
	
    glLoadIdentity();
    glRotatef(60, 0.0f, 1.0f, 0.0f);
	brazos(0.0, 0.0 , 1.66, 0.0f, 0.0f, 3.4f,1);
	
	glLoadIdentity();
    glRotatef(-60, 0.0f, 1.0f, 0.0f);
	brazos(0.0, 0.0 , 1.66, 0.0f, 0.0f, 3.4f,2);
	
	glLoadIdentity();
	brazos(0.0, 0.0 , -1.66, 0.0f, 0.0f, -3.4f,3);
	
	glLoadIdentity();
    glRotatef(60, 0.0f, 1.0f, 0.0f);
	brazos(0.0, 0.0 , -1.66, 0.0f, 0.0f, -3.4f,4);
	
	glLoadIdentity();
    glRotatef(-60, 0.0f, 1.0f, 0.0f);
	brazos(0.0, 0.0 , -1.66, 0.0f, 0.0f, -3.4f,5);
	
   
	
	glFlush();
    glutSwapBuffers();
    

   
}

void init()
{
    glClearColor(0,0,0,0);
    glEnable(GL_DEPTH_TEST);
    ancho = 1600;
    alto = 1600;
    

}
 

void idle()
{
    display();
}
 
 void keyboard(unsigned char key, int x, int y)
{

	
    switch(key)
    {
  
   
	case 'r':
	if (velocidad_automaticac == 0){
			velocidad_automaticac = 1;}
	else{
		velocidad_automaticac = 0;
	}
      break;
      
  /*  case 'p':
	if (perspectiva==0){
			perspectiva=1;}
	else{
		perspectiva=0;
	}
	reshape(ancho,alto);
      break;*/
      
		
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
    glutCreateWindow("Examen");
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutIdleFunc(idle);
    glutTimerFunc(20, timerRotation, 1);
    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
    

}
