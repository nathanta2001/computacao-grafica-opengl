#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define numEstrelas 200
#define pi 3.14159265

GLfloat eixo = 40;

struct Ponto {
    GLfloat x, y;
};

Ponto estrelas[numEstrelas];

GLfloat anguloPlaneta = 0.0f;
GLfloat anguloRotacaoPlaneta = 0.0f;
GLfloat anguloOrbitaLuas = 0.0f;
GLfloat direcaoOrbita = 1.0f;
GLfloat direcaoRotacao = 1.0f;

int translacoes = 0;
int rotacaoPlaneta = 0;

GLfloat raioElipseX = 30.0f;
GLfloat raioElipseY = 20.0f;

bool simulacaoPausada = false;
bool exibirEstrelas = true;
bool orbitaCircular = false;

void animate(int value);
void mouse(int button, int state, int x, int y);

GLuint texturaID[4];

void carregarTextura(GLuint texId, char* arquivo){
	unsigned char* imgData;
	int largura, altura, canais;

	stbi_set_flip_vertically_on_load(true);
	imgData = stbi_load(arquivo, &largura, &altura, &canais, 4);

	if (imgData){
		glBindTexture(GL_TEXTURE_2D, texId);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, largura, altura, 0, GL_RGBA, GL_UNSIGNED_BYTE, imgData);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

		stbi_image_free(imgData);
	}
	else {
		printf("ERRO:: Nao foi possível carregar a textura: %s\n", arquivo);
	}
}
void inicializaCeuEstrelado() {
    srand(time(NULL));
    for (int i = 0; i < numEstrelas; i++) {
        estrelas[i].x = ((float)rand() / RAND_MAX) * 2 * eixo - eixo;
        estrelas[i].y = ((float)rand() / RAND_MAX) * 2 * eixo - eixo;
    }
}

void desenharEstrelas() {
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_POINTS);
    for (int i = 0; i < numEstrelas; i++) {
        glVertex2f(estrelas[i].x, estrelas[i].y);
    }
    glEnd();
}

void desenharSol(GLuint texturaID, GLsizei vertices) {

    glEnable(GL_TEXTURE_2D);                 // Ativa o uso de texturas
    glBindTexture(GL_TEXTURE_2D, texturaID); // Vincula a textura passada
    glColor3f(1.0f, 1.0f, 1.0f);             // Mantém as cores originais da textura


    int i;
    GLfloat r = 5.0f;

    glBegin(GL_TRIANGLE_FAN);
    glTexCoord2f(0.5f, 0.5f);
    glVertex2f(0.0f, 0.0f);
    for (i = 0; i <= vertices; i++) {
        float angle = i * 2.0f * pi / vertices;
        float x = r * cosf(angle);
        float y = r * sinf(angle);
        glTexCoord2f(0.5f + (x/r) * 0.5f, 0.5f + (y/r) * 0.5f);
        glVertex2f(x, y);
    }
    glEnd();
     glDisable(GL_TEXTURE_2D); // desativa textura após o desenho
}

void desenharOrbita() {
    int i;
    int n = 100;
    GLfloat rX, rY;

    if (orbitaCircular) {
        rX = raioElipseX;
        rY = raioElipseX;
    } else {
        rX = raioElipseX;
        rY = raioElipseY;
    }

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINE_LOOP);
    for (i = 0; i <= n; i++) {
        float angle = i * 2.0f * pi / n;
        float x = rX * cosf(angle);
        float y = rY * sinf(angle);
        glVertex2f(x, y);
    }
    glEnd();
}

void desenharPlaneta(GLuint texturaID, GLsizei vertices) {

    glEnable(GL_TEXTURE_2D);                 // Ativa o uso de texturas
    glBindTexture(GL_TEXTURE_2D, texturaID); // Vincula a textura passada
    glColor3f(1.0f, 1.0f, 1.0f);             // Mantém as cores originais da textura

    int i;
    GLfloat r = 2.0f;

    glBegin(GL_TRIANGLE_FAN);
    glTexCoord2f(0.5f, 0.5f);
    glVertex2f(0.0f, 0.0f);
    for (i = 0; i <= vertices; i++) {
        float angle = i * 2.0f * pi / vertices;
        float x = r * cosf(angle);
        float y = r * sinf(angle);
        glTexCoord2f(0.5f + (x/r) * 0.5f, 0.5f + (y/r) * 0.5f);
        glVertex2f(x, y);
    }
    glEnd();
    glDisable(GL_TEXTURE_2D); // desativa textura após o desenho
}

void desenharLuas(GLuint texturaID, GLsizei vertices) {

    glEnable(GL_TEXTURE_2D);                 // Ativa o uso de texturas
    glBindTexture(GL_TEXTURE_2D, texturaID); // Vincula a textura passada
    glColor3f(1.0f, 1.0f, 1.0f);             // Mantém as cores originais da textura

    int i;
    GLfloat r = 0.5f;
    GLfloat raioOrbitaLua = 4.0f;

    GLfloat luax = raioOrbitaLua * cosf(anguloOrbitaLuas);
    GLfloat luay = raioOrbitaLua * sinf(anguloOrbitaLuas);

    glBegin(GL_TRIANGLE_FAN);
    glTexCoord2f(0.5f, 0.5f);
    glVertex2f(luax, luay);
    for (i = 0; i <= vertices; i++) {
        float angle = i * 2.0f * pi / vertices;
        float x = luax + r * cosf(angle);
        float y = luay + r * sinf(angle);
        glTexCoord2f(0.5f + (x/r) * 0.5f, 0.5f + (y/r) * 0.5f);
        glVertex2f(x, y);
    }
    glEnd();
    glDisable(GL_TEXTURE_2D); // desativa textura após o desenho

    glEnable(GL_TEXTURE_2D);                 // Ativa o uso de texturas
    glBindTexture(GL_TEXTURE_2D, texturaID); // Vincula a textura passada
    glColor3f(1.0f, 1.0f, 1.0f);             // Mantém as cores originais da textura

    GLfloat lua1 = raioOrbitaLua * cosf(anguloOrbitaLuas + pi);
    GLfloat lua2 = raioOrbitaLua * sinf(anguloOrbitaLuas + pi);

    glBegin(GL_TRIANGLE_FAN);
    glTexCoord2f(0.5f, 0.5f);
    glVertex2f(lua1, lua2);
    for (i = 0; i <= vertices; i++) {
        float angle = i * 2.0f * pi / vertices;
        float x = lua1 + r * cosf(angle);
        float y = lua2 + r * sinf(angle);
        glTexCoord2f(0.5f + (x/r) * 0.5f, 0.5f + (y/r) * 0.5f);
        glVertex2f(x, y);
    }
    glEnd();
    glDisable(GL_TEXTURE_2D); // desativa textura após o desenho
}

void desenharTexto() {
    char texto[50];
    sprintf(texto, "Translacoes: %d", translacoes);

    glColor3f(1.0f, 0.0f, 0.0f);
    glRasterPos2f(-eixo + 2, eixo - 4);
    for (int i = 0; texto[i] != '\0'; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, texto[i]);
    }

    sprintf(texto, "Rotações do Planeta: %d", rotacaoPlaneta);
    glColor3f(1.0f, 0.0f, 0.0f);
    glRasterPos2f(-eixo + 2, eixo - 6);
    for (int i = 0; texto[i] != '\0'; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, texto[i]);
    }
}

static void resize(int width, int height) {
    glViewport(0, 0, width, height);
}

static void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    if (exibirEstrelas) {
        desenharEstrelas();
    }

    desenharOrbita();
    desenharSol(texturaID[0], 100);
    glPushMatrix();

        GLfloat rX, rY;
        if (orbitaCircular) {
            rX = raioElipseX;
            rY = raioElipseX;
        } else {
            rX = raioElipseX;
            rY = raioElipseY;
        }
        GLfloat planetaX = rX * cosf(anguloPlaneta);
        GLfloat planetaY = rY * sinf(anguloPlaneta);
        glTranslatef(planetaX, planetaY, 0.0f);
        desenharLuas(texturaID[2], 60);
        glRotatef(anguloRotacaoPlaneta * 180.0f / pi, 0.0f, 0.0f, 1.0f);
        desenharPlaneta(texturaID[1], 100);

    glPopMatrix();

    desenharTexto();

    glutSwapBuffers();
}

static void key(unsigned char key, int x, int y) {
    switch (key) {
        case 27:
            glDisable(GL_TEXTURE_2D);
            glDeleteTextures(3, texturaID);
            exit(0);
            break;
        case 'p':
        case 'P':
            simulacaoPausada = !simulacaoPausada; if(!simulacaoPausada) glutPostRedisplay();
            break;
        case 'e':
        case 'E':
            exibirEstrelas = !exibirEstrelas;
            glutPostRedisplay();
            break;
        case 't':
        case 'T':
            orbitaCircular = !orbitaCircular;
            glutPostRedisplay();
            break;
        case 'i':
        case 'I':
            direcaoOrbita *= -1.0f;
            direcaoRotacao *= -1.0f;
            break;
    }
}

void mouse(int button, int state, int x, int y) {
    if (state == GLUT_DOWN) {
        switch (button) {
            case GLUT_LEFT_BUTTON: eixo -= 5.0f; if (eixo < 5.0f) eixo = 5.0f; break;
            case GLUT_RIGHT_BUTTON: eixo += 5.0f; if (eixo > 100.0f) eixo = 100.0f; break;
        }
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluOrtho2D(-eixo, eixo, -eixo, eixo);
        glMatrixMode(GL_MODELVIEW);
        glutPostRedisplay();
    }
}

void animate(int value) {
    if (!simulacaoPausada) {
        anguloPlaneta += 0.02f * direcaoOrbita;

        if (anguloPlaneta > 2.0f * pi) {
            anguloPlaneta -= 2.0f * pi;
            translacoes++;
        } else if (anguloPlaneta < 0.0f) {
            anguloPlaneta += 2.0f * pi;
            translacoes--;
        }

        anguloRotacaoPlaneta += 0.2f * direcaoRotacao;
        if (anguloRotacaoPlaneta > 2.0f * pi) {
            anguloRotacaoPlaneta -= 2.0f * pi;
            rotacaoPlaneta++;
        } else if (anguloRotacaoPlaneta < 0.0f) {
            anguloRotacaoPlaneta += 2.0f * pi;
            rotacaoPlaneta--;
        }

        anguloOrbitaLuas += 0.1f;
    }
    glutTimerFunc(16, animate, 0);
    glutPostRedisplay();
}

void setup(void) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-eixo, eixo, -eixo, eixo);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glEnable(GL_TEXTURE_2D);
	glGenTextures(4, texturaID);
	carregarTextura(texturaID[0], "imagem/sol.jpg");
	carregarTextura(texturaID[1], "imagem/terra.jpg");
	carregarTextura(texturaID[2], "imagem/lua.png");
    glDisable(GL_TEXTURE_2D);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
}

void timerEstrelas(int value) {
    if (!simulacaoPausada) {
        inicializaCeuEstrelado();
    }
    glutTimerFunc(500, timerEstrelas, 0);
}

int main(int argc, char *argv[]) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(700, 700);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Sistema solar com Texturas");

    glutDisplayFunc(display);
    glutKeyboardFunc(key);
    glutMouseFunc(mouse);
    glutReshapeFunc(resize);
    glutTimerFunc(16, animate, 0);
    glutTimerFunc(500, timerEstrelas, 0);

    setup();
    inicializaCeuEstrelado();

    glutMainLoop();

    return 0;
}
