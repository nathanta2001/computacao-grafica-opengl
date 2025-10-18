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

void desenhar_objeto(int numVet, GLenum tipo){
     float angulo, incremento;
     incremento = (2 * M_PI) / numVet; // Ângulo correspondente a 7 pontos igualmente espaçados

     // Desenha pontos formando um círculo
     glBegin(tipo);
        for(angulo = 0; angulo < (2*M_PI); angulo += incremento){
            glVertex2f(20*cos(angulo), 20*sin(angulo)); // Coordenadas (x,y) do ponto
        }
     glEnd();
}

// Função de callback responsável por desenhar os elementos na tela.
static void display(){

    // Define a cor de desenho padrão como preto
    glColor3f(0.0f, 0.0f, 0.0f);

    // Limpa a janela de visualização aplicando a cor de fundo
    glClear(GL_COLOR_BUFFER_BIT);

    glBegin(GL_LINES);
        glColor3f(1.0f, 1.0f, 0.0f);
        glVertex2i(0, 400);
        glVertex2i(0, -400);
        glVertex2i(400, 0);
        glVertex2i(-400, 0);
    glEnd();


    glViewport(0, 0, 200, 200);
    glPointSize(4.0f);
    glColor3f(1.0f, 1.0f, 0.0f);
    desenhar_objeto(7, GL_POINTS);


    glViewport(200, 0, 200, 200);
    glLineWidth(4.0f);
    glColor3f(1.0f, 0.0f, 1.0f);
    desenhar_objeto(7, GL_LINE_LOOP);

    glViewport(200, 200, 200, 200);
    glLineWidth(4.0f);
    glColor3f(1.0f, 1.0f, 1.0f);
    desenhar_objeto(10, GL_LINE_LOOP);


    glViewport(0, 200, 200, 200);
    glLineWidth(4.0f);
    glColor3f(0.0f, 0.0f, 1.0f);
    desenhar_objeto(30, GL_LINE_LOOP);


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
    glutCreateWindow("Desenhos Bidimensionais - Pratica 01");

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
