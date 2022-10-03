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
int velocidad,parar = 1;
int colores = 0;

void reshape(int width, int height)
{
    
    glViewport(0, 0, (GLsizei)width, (GLsizei)height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
	
   glOrtho(-4.0, 4.0, -4.0, 4.0, -4.0, 4.0);
	

    glMatrixMode(GL_MODELVIEW);
  
}

void timerRotation(int value){
	 if (velocidad==0)
		velocidad=1;
	if (parar==0)
		value=0;
	else
		value=1;
	if (velocidad_automaticac==0)
		velocidad_automatica += value *velocidad;
    else
    velocidad_automatica -= value * velocidad;
    velocidad_automatica = velocidad_automatica%360;
    glutTimerFunc(10, timerRotation, value); 

}

void drawFilledCircle(GLfloat x, GLfloat y, GLfloat z, GLfloat radius){
	int i;
	int triangleAmount = 50; 
	

	GLfloat twicePi = 2.0f * 3.14f	;


		glBegin(GL_TRIANGLE_FAN);
			glVertex3f(x, y,z); // centro del circulo
			for(i = 0; i <= triangleAmount;i++) { 
				glVertex3f(
						x + (radius * cos(i *  twicePi / triangleAmount)), 
					y ,
					z+ (radius * sin(i * twicePi / triangleAmount))
				);
			}
		glEnd();

}

void Cabina(float l1, float l2){
	switch(colores)
    {	
	case 0:
		glColor3f(1.0f,0.0f,0.0f);
	break;
	case 1:
		glColor3f(0.0f,1.0f,0.0f);
	break;
	case 2:
		glColor3f(0.0f,0.0f,1.0f);
	break;
	case 3:
		glColor3f(1.0f,1.0f,0.0f);
	break;
	}
    glTranslatef(l1, l2, 0.0f);
    glRotatef(-velocidad_automatica , 0.0f, 0.0f, 1.0f);//anulamos el giro en la propia cabina
    glutSolidCube(0.75);
    glRotatef(velocidad_automatica , 0.0f, 0.0f, 1.0f); //invertimos el giro para que no se traspase a la siguiente cabina
	
	}

void display()
{ 	
	 
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
      
    glLoadIdentity();

    
    glRotatef(45 , 0.0f, 0.0f, 1.0f);
    
    glTranslatef(1.0f, 0.9f, -0.5f);
    glColor3f(1.0f, 3.0, 0.7f);
    glutSolidTorus(0.1, 2.0, 32, 32);
    
    glTranslatef(0.0f,0.0f, 1.0f);
    glColor3f(0.7f, 0.7f, 0.7f);
    glRotatef(velocidad_automatica , 0.0f, 0.0f, 1.0f); 
    
    glutSolidTorus(0.1, 2.0, 32, 32);
    
    //cabinas
    glRotatef(45, 0.0f, 0.0f, 1.f);
    glTranslatef(0.0, 0.0, -0.5f);
    Cabina(2.0,0.0);
	Cabina(-4.0, 0.0);
	Cabina(1.0,1.75);
	Cabina(2.0,0.0);
	Cabina(0.0,-3.5);
	Cabina(-2.0,0.0);
	
    
 
    
    
    
    glLoadIdentity();
   
	glRotatef(45, 1.0f, 0.0f, 0.0f);
   //cilindro
    glTranslatef(0.0f, -1.5f, 0.3f);
	glRotatef(45, 1.0f, 0.0f, 0.0f);
    glColor3f(0.7f, 0.7f, 0.0f);
    glPushMatrix();
    glScalef(3.0f,  1.0f,  1.0f);
	GLUquadricObj *quadratic; 
	quadratic = gluNewQuadric(); 
    gluCylinder(quadratic,1.0f,1.0f,1.0f,32,32);
    //circulo
    glRotatef(90, -1.0f, 0.0f, 0.0f);
    glColor3f(0.7f, 0.7f, 0.7f);
    glTranslatef(0.0f, -0.5f, 0.0f);
    drawFilledCircle(0.0f,0.5f,0.0f, 1.0f );
    //circulo
    glColor3f(0.0f, 0.7f, 0.0f);
    glTranslatef(0.0f, 1.0f, 0.0f);
    drawFilledCircle(0.0f,-0.5f,0.0f, 1.0f );
	glPopMatrix();
	//cono
	glPushMatrix();
	glTranslatef(0.0f, 0.0f, 0.0f);
	glScalef(3.0f,  1.0f,  1.0f);
	glColor3f(0.5f, 0.8f, 0.0f);
	glutSolidCone(0.60f, -2.5f, 30, 30);
	glPopMatrix();
	//cono
	glPushMatrix();
	glTranslatef(0.0f, 2.0f, 0.0f);
	glScalef(3.0f,  1.0f,  1.0f);
	glColor3f(0.5f, 0.8f, 0.5f);
	glutSolidCone(0.60f, -2.5f, 30, 30);
	glPopMatrix();
	
	
	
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
		if (velocidad_automaticac==0){
				velocidad_automaticac=1;}
		else{
			velocidad_automaticac=0;
		}
      break;
	case 's':
		if (parar==0){
				parar=1;}
		else{
			parar=0;
		}
      break;
   
	
	
	
    case 27:   // escape
      exit(0);
      break;
    }
}

void menu_principal( int id){
    switch( id){
    case 0:
        printf("Opcion 1\n");
        break;
    case 1:
        printf("Opcion 2\n");
        break;
    case 2:
        exit(-1);
        break;
    }
}

void menu_visualizacion( int id){
    switch( id){
    case 0:
        colores=0;
        break;
    case 1:
        colores=1;
        break;
    case 2:
        colores=2;
        break;
    case 3:
        colores=3;
        break;
    }
}

void menu_velocidades( int id){
    switch( id){
    case 0:
        velocidad=1;
        break;
    case 1:
    velocidad=2;
        break;    
  
    }
}
void creacionMenus(){
    
    int submenu_visualizacion;
    submenu_visualizacion = glutCreateMenu(menu_visualizacion);
    glutAddMenuEntry("Rojo", 0);
    glutAddMenuEntry("Verde", 1);
    glutAddMenuEntry("Azul", 2);
    glutAddMenuEntry("Amarillo", 3);

    int submenu_velocidades;
    submenu_velocidades = glutCreateMenu(menu_velocidades);
    glutAddMenuEntry("Normal", 0);
    glutAddMenuEntry("Rapido",1 );


    glutCreateMenu(menu_principal);
    glutAddSubMenu("Visualizacion", submenu_visualizacion);
    glutAddSubMenu("Velocidades", submenu_velocidades);
    glutAddMenuEntry("Salir", 2);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
}
 
int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB| GLUT_DEPTH);
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(ancho, alto);
    glutCreateWindow("Noria");
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutIdleFunc(idle);
    glutTimerFunc(20, timerRotation, 1);
    glutKeyboardFunc(keyboard);
    creacionMenus();
    glutMainLoop();
    return 0;
}
