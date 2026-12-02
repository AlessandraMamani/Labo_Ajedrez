#include <GL/glut.h>
#include <string.h>
#include "chess.h"

static int windowWidth = 600, windowHeight = 600;
static void setColor(char c){
  switch(c){
    case '_': glColor3f(1, 1, 1); break;
    case '.': glColor3f(0.8f, 0.8f, 0.8f); break;
    case '=': glColor3f(0.5f, 0.5f, 0.5f); break;
    case '@': glColor3f(0, 0, 0); break;
    case '#': glColor3f(0.1f, 0.1f, 0.1f); break;
    case ":": glColor3f(0.2f, 0.2f, 0.2f); break;
    default: glColor3f(0, 1, 0); break;
  }
}

void interpreter(char** fig){
  int h = 0, w = (int)strlen(fig[0]);
  while(fig[h]) ++h;
  float sx = (float)windowWidth / (w + 4.0f);
  float sy = (float)windowHeight / (h + 4.0f);
  float scale = sx < sy ? sx : sy;
  float x0 = (windowWidth - w * scale) / 2;
  float y0 = (windowHeight - h * scale) / 2;
  glClear(GL_COLOR_BUFFER_BIT);
  glBegin(GL_QUADS);
  for(int j = 0; j < h; ++j)
    for(int i = 0; i < w; ++i){
      setColor(fig[j][i]);
      float x = x0 + i * scale, y = y0 + j * scale;
      glVertex2f(x, y); glVertex2f(x + scale, y);
      glVertex2f(x + scale, y + scale); glVertex2f(x, y + scale);
    }
  glEnd();
  glFlush();
}

static void reshape(int w, int h){
  windowWidth = w > 0 ? w : 1;
  windowHeight = h > 0 ? h : 1;
  glViewport(0, 0, windowWidth, windowHeight);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrtho(0, windowWidth, windowHeight, 0, -1, 1);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
  glutPostRedisplay();
}

int main(int argc, char** argv){
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
  glutInitWindowSize(600, 600);
  glutCreateWindow("Chess");
  glClearColor(0.5f, 0.35f, 0.05f, 1);
  glutReshapeFunc(reshape);
  glutDisplayFunc(display);
  glutMainLoop();
  return 0;
}
