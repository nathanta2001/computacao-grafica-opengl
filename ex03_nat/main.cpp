/*
 * GLUT Shapes Demo
 *
 * Written by Nigel Stewart November 2003
 *
 * This program is test harness for the sphere, cone
 * and torus shapes in GLUT.
 *
 * Spinning wireframe and smooth shaded shapes are
 * displayed until the ESC or q key is pressed.  The
 * number of geometry stacks and slices can be adjusted
 * using the + and - keys.
 */

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <iostream>
#include <math.h>
#include <stdlib.h>

// Função callback chamada sempre que a janela for redimensionada.
static void resize(int width, int height){
    // Define a área de desenho para ocupar toda a janela
    glViewport(0, 0, width, height);

    // Muda para a matriz de projeção (responsável pelo enquadramento da cena)
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity(); // Reseta a matriz de projeção

    // Ajusta a projeção ortogonal mantendo o aspecto da cena
    if (width <= height)
        gluOrtho2D (-40.0f, 40.0f, -40.0f*height/width, 40.0f*height/width);
    else
        gluOrtho2D (-40.0f*width/height, 40.0f*width/height, -40.0f, 40.0f);

    // Retorna para a matriz de modelagem/visualização
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity(); // Reseta transformações acumuladas
}

// Função de callback responsável por desenhar os elementos na tela.
static void display(){
    // Define a cor de desenho padrão como preto
    glColor3f(1.0f, 1.0f, 1.0f);

    // Limpa a janela de visualização aplicando a cor de fundo
    glClear(GL_COLOR_BUFFER_BIT);

    glBegin(GL_QUADS);
        glColor3f(0.0f, 0.0f, 1.0f);
        glVertex2f(-18.0f, 18.0f);
        glVertex2f(18.0f, 18.0f);
        glVertex2f(18.0f, -18.0f);
        glVertex2f(-18.0f, -18.0f);
    glEnd();

    glBegin(GL_TRIANGLES);
        glColor3f(1.0f, 0.0f, 0.0f);
        glVertex2f(-18.0f, 18.0f);
        glVertex2f(18.0f, 18.0f);
        glVertex2f(0.0f, 30.0f);
    glEnd();

    glBegin(GL_QUADS);
        glColor3f(0.5f, 0.5f, 0.5f);
        glVertex2f(-8.0f, 6.0f);
        glVertex2f(4.0f, 6.0f);
        glVertex2f(4.0f, -17.0f);
        glVertex2f(-8.0f, -17.0f);
    glEnd();

    glBegin(GL_QUADS);
        glColor3f(0.5f, 0.5f, 0.5f);
        glVertex2f(6.0f, 4.0f);
        glVertex2f(10.0f, 4.0f);
        glVertex2f(10.0f, 0.0f);
        glVertex2f(6.0f, 0.0f);

        glVertex2f(11.0f, 4.0f);
        glVertex2f(15.0f, 4.0f);
        glVertex2f(15.0f, 0.0f);
        glVertex2f(11.0f, 0.0f);

        glVertex2f(6.0f, -1.0f);
        glVertex2f(10.0f, -1.0f);
        glVertex2f(10.0f, -5.0f);
        glVertex2f(6.0f, -5.0f);

        glVertex2f(11.0f, -1.0f);
        glVertex2f(15.0f, -1.0f);
        glVertex2f(15.0f, -5.0f);
        glVertex2f(11.0f, -5.0f);
    glEnd();


    // Executa todos os comandos pendentes de desenho
    glFlush();
}

// Função de callback para tratamento de eventos do teclado.
static void key(unsigned char key, int x, int y){
    // Encerra o programa quando a tecla ESC (código 27) é pressionada.
    if (key == 27)
        exit(0);
}

// Configurações iniciais de visualização (sistema de coordenadas).
void setup(void){
    glViewport(0, 0, 400, 400);               // define a área inicial de renderização
    gluOrtho2D(-40.0f, 40.0f, -40.0f, 40.0f); // sistema de coordenadas 2D
}

// Programa principal
int main(int argc, char *argv[]){
    // Inicializa a biblioteca GLUT
    glutInit(&argc, argv);

    // Define o modo de exibição (buffer simples + modelo de cores RGB)
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

    // Define o tamanho inicial da janela em pixels
    glutInitWindowSize(400, 400);

    // Define a posição inicial da janela na tela
    glutInitWindowPosition(100, 100);

    // Cria a janela e define o título
    glutCreateWindow("Desenhos Bidimensionais - exemplo 03 casa");

    // Registra as funções de callback do GLUT
    glutDisplayFunc(display);   // redesenho
    glutKeyboardFunc(key);      // eventos do teclado
    glutReshapeFunc(resize);    // redimensionamento da janela

    // Executa as configurações iniciais de visualização
    setup();

    // Inicia o loop principal de eventos da GLUT
    glutMainLoop();

    return 0;
}
