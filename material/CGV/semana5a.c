#include <stdio.h>
#include <math.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

GLint ancho=400;
GLint alto=400;

//Angulos de articulación 1
GLfloat angulos[3] = {0.0f,0.0f,0.0f};

GLint perspectiva = 1;
GLfloat angleArm = 90.0f;
GLfloat angleMain = 0.0f;
GLfloat angleSecond = 0.0f;
int goingUp = 1;
int invert = 0;
int stop = 0;
int colores = 0;
int rapido = 1;

void reshape(int w, int h)
{
    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if(perspectiva)
        gluPerspective(60.0f, (GLfloat)w/(GLfloat)h, 1.0f, 20.0f);
    else       
        glOrtho(-4,4, -4, 4, 1, 10);
    glMatrixMode(GL_MODELVIEW);

}

void drawFilledCircle(GLfloat x, GLfloat y, GLfloat radius){
	int i;
	int triangleAmount = 20; //# of triangles used to draw circle
	
	//GLfloat radius = 0.8f; //radius
	GLfloat twicePi = 2.0f * 3.14f;
	
	glBegin(GL_TRIANGLE_FAN);
		glVertex2f(x, y); // center of circle
		for(i = 0; i <= triangleAmount;i++) { 
			glVertex2f(
		            x + (radius * cos(i *  twicePi / triangleAmount)), 
			    y + (radius * sin(i * twicePi / triangleAmount))
			);
		}
	glEnd();
}


void display()
{ 
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    
    //Dibujar base
    glColor3f(0.5f, 0.5f, 1.0f);
    glTranslatef(0.0f, -2.0f, -5.0f);
    glRotatef(270, 1.0f, 0.0f, 0.0f);
    glRotatef(angleMain, 0.0f, 0.0f, 1.0f);
    glPushMatrix();
    glScalef(1.0f,0.5f,1.0f);
    glutSolidCone(0.8f,2,20,20);
    glPopMatrix();

    //Dibujar brazo
    glTranslatef(0.0f, -0.15f, 2.0f);
    glColor3f(0.4f, 0.4f, 0.4f);
    glRotatef(angleArm, 0.0f, 1.0f, 0.0f);
    glTranslatef(0.0f, 0.0f, 0.9f);
    glPushMatrix(); 
    glScalef(0.3f, 0.3f, 1.8f);        
    glutSolidCube(1);
    glPopMatrix();

    //Dibujar extremo
    glColor3f(0.5f,1.0f,1.0f);
    glTranslatef(0.0f, -0.4f, 0.8f);
    glRotatef(180-angleArm,0.0f,1.0f,0.0f);
    glPushMatrix();
    glScalef(1.0f,1.0f,0.5f);
    glutSolidCube(0.5f);
    glPopMatrix();

    //Dibujar cubos
    if(colores==0)
        glColor3f(1.0f,0.0f,0.0f);
    else if(colores==1)
        glColor3f(0.0f,1.0f,0.0f);
    else if(colores==2)
        glColor3f(0.0f,0.0f,1.0f);
    else if(colores==3)    
        glColor3f(1.0f,1.0f,0.0f);
    
    glTranslatef(0.0f,0.0f,-0.2f);
    glTranslatef(0.12f,0.12f,0.0f);
    glutSolidCube(0.2f);
    glTranslatef(-0.24f,0.0f,0.0f);
    glutSolidCube(0.2f);
    glTranslatef(0.0f,-0.24f,0.0f);
    glutSolidCube(0.2f);
    glTranslatef(0.24f,0.0f,0.0f);
    glutSolidCube(0.2f);

    if(!(stop%2)){
        if(invert%2)
            angleArm+=1.0f*rapido;
        else
            angleArm-=1.0f*rapido;    
    }    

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
    case 'r':
    case 'R':
      invert++;
      break;

    case 's':
    case 'S':
      stop++;
      break;
  

    case 'p':
    case 'P':
      perspectiva=1;
      reshape(ancho,alto);
      break;
 
    case 'o':
    case 'O':
      perspectiva=0;
      reshape(ancho,alto);
      break;

    case 'q':
    case 'Q':
        angleMain+=1.f;
        break;

    case 'a':
    case 'A':
        angleMain-=1.f;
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
        rapido=1;
        break;
    case 1:
        rapido=2;
        break;    
    case 2:
        rapido=3;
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
    glutAddMenuEntry("Lento", 0);
    glutAddMenuEntry("Normal", 1);
    glutAddMenuEntry("Rapido", 2);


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
    glutCreateWindow("Examen");
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutIdleFunc(idle);
    glutKeyboardFunc(keyboard);
    creacionMenus();
    glutMainLoop();
    return 0;
}
