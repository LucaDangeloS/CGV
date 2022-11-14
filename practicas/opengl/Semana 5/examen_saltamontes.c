#include <stdio.h>
#include <math.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

GLint WIDTH = 500;
GLint HEIGHT = 500;

int auto_rotate, rotation_toggle, auto_swing_1;
int velocidad = 1;
int perspective = 0;
int value1 = 1;
int value2 = 1;
int auto_swing_2 = 45;

void reshape(int w, int h)
{

    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

	if (perspective) {
        gluPerspective(70.0f, (GLfloat)w / (GLfloat)h, 1.0f, 20.0f);
        glTranslatef(0.0f, 0.0f, -8.0f);
        glRotatef(35.0f, 1.0f, 0.0f, 0.0f);
    } else
        glOrtho(-4.0, 4.0, -4.0, 4.0, -4.0, 10);

    glMatrixMode(GL_MODELVIEW);
}
void timerRotation(int value) {

	if (auto_swing_1 >= 45)
		value1 =- 1;
	else if (auto_swing_1 <= 0)
		value1 = 1;
	auto_swing_1 += value1;
	
	if (auto_swing_2 >= 45)
		value2 = -1;
	else if (auto_swing_2 <= 0)
		value2 = 1;
	auto_swing_2 += value2;
	
	if (!rotation_toggle)
		auto_rotate += value;
    else
		auto_rotate -= value;
    auto_rotate = auto_rotate % 360;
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

void brazos(float x, float y,float z, float cx, float cy,float cz, int n) {
	
    glColor3f(1.0f, 0.0f, 1.0f);
	glTranslatef(0.0f, 2.0f, 0.0f);
	glRotatef(auto_rotate, 0.0f, 1.0f, 0.0f);

    
    
	switch(n)
    {
	case 0:
        glRotatef(auto_swing_1, 1.0f, 0.0f, 0.0f);
        break;
    case 1:
    case 2:
        glRotatef(auto_swing_2, 1.0f, 0.0f, 0.0f);
        break;
    case 3:
        glRotatef(-auto_swing_2, 1.0f, 0.0f, 0.0f);
       break;
    case 4:
    case 5:
        glRotatef(-auto_swing_1, 1.0f, 0.0f, 0.0f);
        break;
    }
	//glRotatef(velocidad_automaticac, 1.0f, 0.0f, 0.0f);
    glPushMatrix();
    glutSolidSphere(0.5f, 0, 0);
    
    
	glColor3f(1.0f, 1.0f, 1.0f);
	glTranslatef(x, y, z);
	
	glScalef(0.5f,  0.5f,  3.0f);
	glutSolidCube(1);
	glPopMatrix();
	glColor3f(0.5f, 0.0f, 1.0f);
	glTranslatef(cx, cy, cz);
	switch(n)
    {
	case 0:
        glRotatef(-auto_swing_1, 1.0f, 0.0f, 0.0f);
        break;
    case 1:
    case 2:
        glRotatef(-auto_swing_2, 1.0f, 0.0f, 0.0f);
        break;
    case 3:
        glRotatef(auto_swing_2, 1.0f, 0.0f, 0.0f);
       break;
    case 4:
    case 5:
        glRotatef(auto_swing_1, 1.0f, 0.0f, 0.0f);
        break;
    }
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
	
	// glLoadIdentity();
	// brazos(0.0, 0.0 , 1.66, 0.0f, 0.0f, 3.4f, 0);
	
    // glLoadIdentity();
    // glRotatef(60, 0.0f, 1.0f, 0.0f);
	// brazos(0.0, 0.0 , 1.66, 0.0f, 0.0f, 3.4f, 1);
	
	// glLoadIdentity();
    // glRotatef(-60, 0.0f, 1.0f, 0.0f);
	// brazos(0.0, 0.0 , 1.66, 0.0f, 0.0f, 3.4f, 2);
	
	// glLoadIdentity();
	// brazos(0.0, 0.0 , -1.66, 0.0f, 0.0f, -3.4f, 3);
	
	// glLoadIdentity();
    // glRotatef(60, 0.0f, 1.0f, 0.0f);
	// brazos(0.0, 0.0 , -1.66, 0.0f, 0.0f, -3.4f, 4);
	
	// glLoadIdentity();
    // glRotatef(-60, 0.0f, 1.0f, 0.0f);
	// brazos(0.0, 0.0 , -1.66, 0.0f, 0.0f, -3.4f, 5);
	
	
	glFlush();
    glutSwapBuffers();
    
}

void init()
{
    glClearColor(0,0,0,0);
    glEnable(GL_DEPTH_TEST);
    WIDTH = 1600;
    HEIGHT = 1600;
    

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
	if (rotation_toggle == 0){
			rotation_toggle = 1;}
	else{
		rotation_toggle = 0;
	}
    break;

	case 'p':
    case 'P':
        perspective = 1;
        reshape(WIDTH, HEIGHT);
        break;
    case 'o':
    case 'O':
        perspective = 0;
        reshape(WIDTH, HEIGHT);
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
    glutInitWindowSize(WIDTH, HEIGHT);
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
