#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <vector>
#include <iostream>

using namespace std;
struct p {
    float x, y;
};

std:: vector<p> pontos;

// Fun  o de callback chamada sempre que a janela   redimensionada.
static void resize(int width, int height){
    glViewport(0, 0, width, height);
}

// Desenha os eixos
void desenharEixos(void){
     glBegin(GL_LINES);
       glVertex2i(0, 40); //eixo Y
       glVertex2i(0, -40);
       glVertex2i(-40, 0);//eixo X
       glVertex2i(40, 0);
     glEnd();
}

static void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Configura o sistema de coordenadas (Mundo Lógico)
    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluOrtho2D(-40.0, 40.0, -40.0, 40.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glColor3f(1.0f, 1.0f, 0.0f);
    desenharEixos();

    glPointSize(5.0f);

    glColor3f(1.0f, 0.0f, 0.0f);

    glBegin(GL_POINTS);
        for (const auto& ponto : pontos) {
            glVertex2f(ponto.x, ponto.y);
        }
    glEnd();

    glFlush();
}

// Fun  o de callback para tratamento de eventos do teclado.
static void key(unsigned char key, int x, int y){
    // Encerra o programa quando a tecla ESC (c digo 27)   pressionada.
    if (key == 27)
        exit(0);
}

// Fun  o de callback para tratamento de eventos do mouse.
static void mouse(int button, int state, int x, int y){

    if ((button == GLUT_LEFT_BUTTON) && (state == GLUT_DOWN)){
            cout << "x_tela: " << x << "\t y_tela: " << y << endl;
            cout << "x_tela_SRU: " << x-200 << "\t y_tela_SRU: " << 200-y << endl;
    }
    float ortho_left = -40.0, ortho_right = 40.0, ortho_bottom = -40.0, ortho_top = 40.0;

    p novoPonto;
    novoPonto.x = ortho_left + ((float)x / 400) * (ortho_right - ortho_left);
    novoPonto.y = ortho_bottom + ((float)(400 - y) / 400) * (ortho_top - ortho_bottom);
    pontos.push_back(novoPonto);


    glutPostRedisplay();
}

// Configura  es iniciais de visualiza  o (sistema de coordenadas).
void setup(void){
    glViewport(0, 0, 400, 400);               // define a  rea inicial de renderiza  o
    gluOrtho2D(-40.0f, 40.0f, -40.0f, 40.0f); // sistema de coordenadas 2D

    // Define a cor de desenho padr o como branco
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

    // Limpa a janela de visualiza  o aplicando a cor de fundo
    glClear(GL_COLOR_BUFFER_BIT);

    // Configura a espessura da linha, define a cor amarela e desenha os eixos
    glLineWidth(2.0f);
    glColor3f(1.0f, 1.0f, 0.0f);
    desenharEixos();


}

// Programa principal
int main(int argc, char *argv[]){
    // Inicializa a biblioteca GLUT
    glutInit(&argc, argv);

    // Define o modo de exibi  o (buffer simples + modelo de cores RGB)
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

    // Define o tamanho inicial da janela em pixels
    glutInitWindowSize(400, 400);

    // Define a posi  o inicial da janela na tela
    glutInitWindowPosition(100, 100);

    // Cria a janela e define o t tulo
    glutCreateWindow("Pontos e Coordenadas");

    // Registra as fun  es de callback do GLUT
    glutDisplayFunc(display);   // redesenho
    glutKeyboardFunc(key);      // eventos do teclado
    glutReshapeFunc(resize);    // redimensionamento da janela
    glutMouseFunc(mouse);    // eventos do mouse

    // Executa as configura  es iniciais de visualiza  o
    setup();

    // Inicia o loop principal de eventos da GLUT
    glutMainLoop();

    return 0;
}
