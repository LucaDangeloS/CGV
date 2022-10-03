#include <stdio.h>
#include <math.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

GLint ancho=500;
GLint alto=500;

GLfloat angulo[8][3] = {{0.0f,0.0f,0.0f},{0.0f,0.0f,0.0f},{0.0f,0.0f,0.0f},{0.0f,0.0f,0.0f},{0.0f,0.0f,0.0f},{0.0f,0.0f,0.0f},{0.0f,0.0f,0.0f},{0.0f,0.0f,0.0f}};
int relleno,velocidad_automatica,velocidad_automaticac =0;
int articulacion;
int velocidad =1;


void reshape(int width, int height)
{
    
    glViewport(0, 0, (GLsizei)width, (GLsizei)height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

   glOrtho(-4.0, 4.0, -4.0, 4.0, -4.0, 4.0);
	

    glMatrixMode(GL_MODELVIEW);
  
}


  

void extremidades(float ladox, float ladoy, int extremidad) {
	glTranslatef(ladox, ladoy, 0.0f);
    glColor3f(1.0f, 2.0f, 0.0f); 
    glRotatef(angulo[extremidad][0], 1.0f, 0.0f, 0.0f);
    glRotatef(angulo[extremidad][1], 0.0f, 1.0f, 0.0f);
    glRotatef(angulo[extremidad][2], 0.0f, 0.0f, 1.0f);
    if (relleno==0)
		glutSolidSphere(0.4f, 15, 15);
    else
		glutWireSphere(0.4f, 15, 15);
   
	glColor3f(1.0f, 0.0f, 0.0f);
	glTranslatef(0.0f, -1.0f, 0.0f);
	glPushMatrix();
    glScalef(0.5f,  1.4f,  0.5f);
    
    if (relleno==0)
		glutSolidCube(1);
	else
		glutWireCube(1);
	glPopMatrix();	
	glColor3f(1.0f, 0.0f, 1.0f);
    glTranslatef(0.0f, -0.7f, 0.0f);
    
	
    glRotatef(angulo[extremidad+1][0], 1.0f, 0.0f, 0.0f);
    glRotatef(angulo[extremidad+1][1], 0.0f, 1.0f, 0.0f);
    glRotatef(angulo[extremidad+1][2], 0.0f, 0.0f, 1.0f);
	if (relleno==0)
		glutSolidSphere(0.4f, 15, 15);
    else
		glutWireSphere(0.4f, 15, 15);
   
    glColor3f(0.0f, 1.0f, 1.0f);
    glTranslatef(0.0f, -1.0f, 0.0f);
    
   
	glScalef(0.5f,  1.4f,  0.5f);
	if (relleno==0)
		glutSolidCube(1);
	else
		glutWireCube(1);
	 
   
	
	}



void menu_1( int id){
    switch( id){
    case 0:
        relleno=0;
        break;
    case 1:
        relleno=1;
        break;
    case 2:
    if (velocidad_automaticac>0)
     velocidad_automaticac=0;
    else
    velocidad_automaticac=1;
    break;
    }
}
void menu_2( int id){
    switch( id){
    case 0:
        velocidad=1;
        break;
    case 1:
        velocidad=2;
        break;
    case 2:
        velocidad=4;
        break;
    case 3:
        velocidad=8;
        break;
       
    }
}
void timerRotation(int value){
	if (velocidad_automaticac>0){
    velocidad_automatica += value;
    velocidad_automatica = velocidad_automatica%360;}
    glutTimerFunc(10, timerRotation, value); 
}
void display()
{ 	
	 
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
   
    glLoadIdentity();
    
    glColor3f(0.0f, 2.0f, 0.0f);
    glTranslatef(0.0f, 1.5f, -1.4f);
    if (relleno==0)
		glutSolidCube(2);
	else
		glutWireCube(2);
	
	glLoadIdentity();
	extremidades(1.4,2.0,0);
	
	
	glLoadIdentity();
	extremidades(-1.4,2.0,2);
	
	glLoadIdentity();
	extremidades(-0.75,0.1,4);
	
	glLoadIdentity();
	extremidades(0.75,0.1,6);
	
	glLoadIdentity();
	glColor3f(1.0f, 1.5f, 1.0f);
    glTranslatef(0.0f, 3.0f, -1.4f);
	if (relleno==0)
		glutSolidCube(1);
	else
		glutWireCube(1);
	
	
	
	angulo[4][1]=velocidad_automatica;
	angulo[6][1]=velocidad_automatica;

	
	
	glFlush();
    glutSwapBuffers();
    

   
}

void init()
{
    glClearColor(0,0,0,0);
    glEnable(GL_DEPTH_TEST);
    ancho = 1600;
    alto = 1600;
    
   int submenu1 = glutCreateMenu(menu_1);
glutAddMenuEntry("Solido", 0);
glutAddMenuEntry("Alambre", 1);

int submenu2 = glutCreateMenu(menu_2);
glutAddMenuEntry("x1", 0);
glutAddMenuEntry("x2", 1);
glutAddMenuEntry("x4", 2);
glutAddMenuEntry("x8", 3);

glutCreateMenu(menu_1);
glutAddSubMenu("Visual", submenu1);
glutAddSubMenu("Velocidad", submenu2);
glutAddMenuEntry("Giro automatico on/off", 2);
glutAttachMenu(GLUT_RIGHT_BUTTON);
}
 

void idle()
{
    display();
}

void mouse (int button, int state, int x, int y){}

 void glutMouseFunc(void (mouse)(int button, int state, int x, int y)){
	 if ( (glutGetModifiers() == GLUT_LEFT_BUTTON) &&(glutGetModifiers() == GLUT_ACTIVE_SHIFT)){
		angulo[0][1]+=25;
		angulo[2][1]+=25;}
	 } //Deberia rotar los brazos sobre el eje y 25º cada vez que se pulsara el shift y el clic derecho del ratón a la vez
 
 void keyboard(unsigned char key, int x, int y)
{
	
    switch(key)
    {
  
   // mantenemos el giro de los ejes igual que en el ejercicio anterior
	case 'q':
			angulo[articulacion][0]+=velocidad;
      break;
      
    case 'a':
	angulo[articulacion][0]-=velocidad;
      break;
      
    case 'w':
	angulo[articulacion][1]+=velocidad;
      break;
      
    case 's':
	angulo[articulacion][1]-=velocidad;
      break;
      
    case 'e':
		angulo[articulacion][2]+=+velocidad;
      break;
      
    case 'd':
	angulo[articulacion][2]-=velocidad;
      break;
      
    case '1':                      //Usamos los números para selecionar cada articulacion
			articulacion=0;
		break;
		
	case '2':
			articulacion=1;
		break;
		
	case '3':
			articulacion=2;
		break;
		
	case '4':
			articulacion=3;
		break;
		
	case '5':
			articulacion=4;
		break;
	
	case '6':
			articulacion=5;
		break;
	
	case '7':
			articulacion=6;
		break;
	
	case '8':
			articulacion=7;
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
    glutCreateWindow("Robocop");
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutIdleFunc(idle);
    glutTimerFunc(10, timerRotation, 1); //hacemos que gire un grado cada 10 ms
    glutKeyboardFunc(keyboard);
    glutMouseFunc(&mouse);
    glutMainLoop();
    return 0;
}
