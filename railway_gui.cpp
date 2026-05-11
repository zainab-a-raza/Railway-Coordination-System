#include <GL/glut.h>
#include <pthread.h>
#include <sstream>
#include <vector>
#include "train_state.h"

extern void startSimulation();

void drawTrain(float x, float y, TrainStatus status, int priority) {
    if(status == WAITING) glColor3f(1,1,0);
    else if(status == IN_TUNNEL) glColor3f(0,1,0);
    else glColor3f(1,0.2f,0.2f);

    glBegin(GL_QUADS);
    glVertex2f(x-0.04f, y-0.025f);
    glVertex2f(x+0.04f, y-0.025f);
    glVertex2f(x+0.04f, y+0.025f);
    glVertex2f(x-0.04f, y+0.025f);
    glEnd();

    std::stringstream ss;
    ss << "P" << priority;
    glRasterPos2f(x-0.02f, y+0.04f);
    for(char c : ss.str()) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);
}

void drawTrack(float y) {
    glColor3f(0.3f,0.3f,0.3f);
    glBegin(GL_QUADS);
    glVertex2f(-1,y-0.04f); glVertex2f(1,y-0.04f);
    glVertex2f(1,y+0.04f); glVertex2f(-1,y+0.04f);
    glEnd();
}

void drawTunnel() {
    glColor4f(0.2f,0.2f,0.2f,0.8f);
    glBegin(GL_QUADS);
    glVertex2f(-0.15f,-0.6f);
    glVertex2f(0.15f,-0.6f);
    glVertex2f(0.15f,0.6f);
    glVertex2f(-0.15f,0.6f);
    glEnd();

    pthread_mutex_lock(&queueMutex);
    if(waitingQueue.empty()) glColor3f(0,1,0);
    else glColor3f(1,0,0);
    pthread_mutex_unlock(&queueMutex);

    glBegin(GL_QUADS);
    glVertex2f(-0.03f,0.62f);
    glVertex2f(0.03f,0.62f);
    glVertex2f(0.03f,0.72f);
    glVertex2f(-0.03f,0.72f);
    glEnd();
}

void display() {
    glClearColor(0.15f,0.15f,0.15f,1);
    glClear(GL_COLOR_BUFFER_BIT);

    drawTrack(0.5f); drawTrack(0.2f); drawTrack(-0.2f); drawTrack(-0.5f);
    drawTunnel();

    pthread_mutex_lock(&trainMutex);
    for(auto &t : trains)
        drawTrain(t.x, t.y, t.status, t.priority);

    std::stringstream ss;
    ss << "Throughput: " << trainsPassed;
    glRasterPos2f(-0.95f,0.85f);
    for(char c : ss.str()) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    pthread_mutex_unlock(&trainMutex);

    // Button
    if(isPaused) glColor3f(0.2f,0.5f,0.2f);
    else glColor3f(0.5f,0.2f,0.2f);

    glBegin(GL_QUADS);
    glVertex2f(0.65f,0.75f);
    glVertex2f(0.95f,0.75f);
    glVertex2f(0.95f,0.90f);
    glVertex2f(0.65f,0.90f);
    glEnd();

    glColor3f(1,1,1);
    glBegin(GL_LINE_LOOP);
    glVertex2f(0.65f,0.75f);
    glVertex2f(0.95f,0.75f);
    glVertex2f(0.95f,0.90f);
    glVertex2f(0.65f,0.90f);
    glEnd();

    std::string label = isPaused ? "PLAY" : "PAUSE";
    glRasterPos2f(0.75f,0.82f);
    for(char c:label) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18,c);

    glutSwapBuffers();
}

void keyboard(unsigned char key,int,int){
    if(key=='p'||key=='P') isPaused=true;
    if(key=='r'||key=='R') isPaused=false;
}

void mouse(int button,int state,int x,int y){
    if(button==GLUT_LEFT_BUTTON && state==GLUT_DOWN){
        float glX=(x/1000.0f)*2-1;
        float glY=1-(y/600.0f)*2;
        if(glX>0.65f && glX<0.95f && glY>0.75f && glY<0.90f)
            isPaused=!isPaused;
    }
}

void update(int){
    glutPostRedisplay();
    glutTimerFunc(16,update,0);
}

int main(int argc,char** argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB);
    glutInitWindowSize(1000,600);
    glutCreateWindow("Railway Simulator");

    startSimulation();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);
    glutTimerFunc(16,update,0);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);

    glutMainLoop();
    return 0;
}
