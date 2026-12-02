
#include <GL/glut.h>
#include <cmath>
#include <string>

const float PI = 3.14159265f;

int frame = 0;
float magicianX = -1.2f;

// Draw Circle
void circle(float x, float y, float r)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);

    for (int i = 0; i <= 60; i++)
    {
        float a = 2 * PI * i / 60;
        glVertex2f(x + r * cos(a),
                   y + r * sin(a));
    }

    glEnd();
}

// Draw Rectangle
void rect(float x1, float y1, float x2, float y2)
{
    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

// Draw Text
void printText(float x, float y, const char* str)
{
    glRasterPos2f(x, y);

    for (int i = 0; str[i] != '\0'; i++)
    {
        glutBitmapCharacter(
            GLUT_BITMAP_HELVETICA_18, str[i]);
    }
}

// Draw Star
void drawStar(float x, float y, float size)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);

    for (int i = 0; i <= 10; i++)
    {
        float a = i * PI / 5;
        float r = (i % 2 == 0) ? size : size * 0.4f;

        glVertex2f(x + cos(a) * r,
                   y + sin(a) * r);
    }

    glEnd();
}

// Stage Design
void drawStage()
{
    // Background
    glColor3f(0.08f, 0.01f, 0.20f);
    rect(-1, -1, 1, 1);

    // Curtains
    glColor3f(0.65f, 0.02f, 0.15f);
    rect(-1, -0.65f, -0.82f, 1);
    rect(0.82f, -0.65f, 1, 1);

    // Top Curtain
    glColor3f(0.85f, 0.03f, 0.18f);
    rect(-1, 0.82f, 1, 1);

    // Stage Floor
    glColor3f(0.40f, 0.15f, 0.06f);
    rect(-1, -1, 1, -0.70f);

    // Floor Border
    glColor3f(1.0f, 0.75f, 0.0f);
    rect(-1, -0.70f, 1, -0.67f);

    // Decorative Lights
    for (int i = 0; i < 8; i++)
    {
        float x = -0.85f + i * 0.24f;

        glColor3f(1.0f, 0.85f, 0.1f);
        circle(x, 0.76f, 0.025f);
    }
}

// Draw Magician
void drawMagician()
{
    glPushMatrix();

    glTranslatef(magicianX, 0, 0);

    // Legs
    glColor3f(0.08f, 0.08f, 0.25f);
    rect(-0.12f, -0.55f, -0.03f, -0.20f);
    rect(0.05f, -0.55f, 0.14f, -0.20f);

    // Shoes
    glColor3f(0.02f, 0.02f, 0.02f);
    rect(-0.16f, -0.58f, -0.02f, -0.53f);
    rect(0.04f, -0.58f, 0.19f, -0.53f);

    // Body
    glColor3f(0.05f, 0.05f, 0.18f);
    rect(-0.18f, -0.20f, 0.18f, 0.23f);

    // Shirt
    glColor3f(1, 1, 1);
    rect(-0.05f, -0.18f, 0.05f, 0.20f);

    // Bow Tie
    glColor3f(1, 0, 0);
    drawStar(0, 0.16f, 0.04f);

    // Head
    glColor3f(1.0f, 0.72f, 0.48f);
    circle(0, 0.38f, 0.15f);

    // Eyes
    glColor3f(0, 0, 0);
    circle(-0.05f, 0.40f, 0.012f);
    circle(0.05f, 0.40f, 0.012f);

    // Smile
    glColor3f(0.6f, 0, 0);
    glLineWidth(2);

    glBegin(GL_LINE_STRIP);
    glVertex2f(-0.04f, 0.32f);
    glVertex2f(0, 0.30f);
    glVertex2f(0.04f, 0.32f);
    glEnd();

    // Hat
    glColor3f(0.02f, 0.02f, 0.04f);
    rect(-0.20f, 0.51f, 0.20f, 0.56f);
    rect(-0.14f, 0.56f, 0.14f, 0.75f);

    // Hat Ribbon
    glColor3f(0.9f, 0.02f, 0.12f);
    rect(-0.14f, 0.59f, 0.14f, 0.64f);

    // Arms
    glColor3f(1.0f, 0.72f, 0.48f);
    glLineWidth(7);

    float handY = 0.12f + 0.05f * sin(frame * 0.08f);

    glBegin(GL_LINES);

    glVertex2f(-0.15f, 0.12f);
    glVertex2f(-0.30f, -0.02f);

    glVertex2f(0.15f, 0.12f);
    glVertex2f(0.30f, handY);

    glEnd();

    circle(-0.30f, -0.02f, 0.035f);
    circle(0.30f, handY, 0.035f);

    // Magic Wand
    glPushMatrix();

    glTranslatef(0.30f, handY, 0);
    glRotatef(30 * sin(frame * 0.08f), 0, 0, 1);

    glColor3f(1, 1, 1);
    glLineWidth(5);

    glBegin(GL_LINES);
    glVertex2f(0, 0);
    glVertex2f(0.20f, 0.28f);
    glEnd();

    glColor3f(1, 1, 0);
    drawStar(0.20f, 0.28f, 0.05f);

    glPopMatrix();
    glPopMatrix();
}

// Draw Magic Hat
void drawMagicHat()
{
    glColor3f(0.02f, 0.02f, 0.05f);

    rect(0.23f, -0.35f, 0.62f, -0.04f);
    rect(0.15f, -0.39f, 0.70f, -0.32f);

    glColor3f(0.9f, 0, 0.12f);
    rect(0.23f, -0.12f, 0.62f, -0.06f);

    // Golden Decoration
    glColor3f(1, 0.8f, 0);
    circle(0.42f, -0.08f, 0.025f);
}

// Draw Rabbit
void drawRabbit(float rise)
{
    glPushMatrix();

    glTranslatef(0, rise, 0);

    // Ears
    glColor3f(1, 1, 1);
    rect(0.34f, -0.05f, 0.40f, 0.16f);
    rect(0.45f, -0.05f, 0.51f, 0.16f);

    // Pink Inner Ears
    glColor3f(1, 0.4f, 0.55f);
    rect(0.36f, -0.03f, 0.38f, 0.13f);
    rect(0.47f, -0.03f, 0.49f, 0.13f);

    // Face
    glColor3f(1, 1, 1);
    circle(0.42f, -0.08f, 0.12f);

    // Eyes
    glColor3f(0, 0, 0);
    circle(0.38f, -0.06f, 0.012f);
    circle(0.46f, -0.06f, 0.012f);

    // Nose
    glColor3f(1, 0.2f, 0.4f);
    circle(0.42f, -0.10f, 0.018f);

    // Body
    glColor3f(1, 1, 1);
    circle(0.42f, -0.22f, 0.09f);

    // Tail
    circle(0.51f, -0.22f, 0.035f);

    glPopMatrix();
}

// Magic Stars
void drawMagicStars()
{
    for (int i = 0; i < 15; i++)
    {
        float x = -0.75f + (i % 5) * 0.35f;
        float y = 0.05f + (i / 5) * 0.22f;

        float s = 0.025f + 0.012f * sin(frame * 0.1f + i);

        glColor3f(1, 0.85f, 0.1f);
        drawStar(x, y, s);
    }
}

// Floating Color Balls
void drawBalls()
{
    float y = 0.15f + 0.12f * sin(frame * 0.06f);

    glColor3f(1, 0.05f, 0.05f);
    circle(0.78f, y, 0.07f);

    glColor3f(0.0f, 0.8f, 1.0f);
    circle(0.86f, y + 0.22f, 0.06f);

    glColor3f(1, 0.8f, 0.0f);
    circle(0.70f, y + 0.38f, 0.06f);

    glColor3f(0.3f, 1, 0.2f);
    circle(-0.75f, y + 0.25f, 0.06f);
}

// Ending Scene
void drawEnding()
{
    glColor3f(0.1f, 0.02f, 0.25f);
    rect(-1, -1, 1, 1);

    glColor3f(1, 0.8f, 0);
    for (int i = 0; i < 20; i++)
    {
        float x = -0.9f + (i % 5) * 0.45f;
        float y = -0.7f + (i / 5) * 0.45f;

        drawStar(x, y, 0.04f);
    }

    glColor3f(1, 0.85f, 0.1f);
    printText(-0.38f, 0.25f, "THANK YOU!");

    glColor3f(1, 1, 1);
    printText(-0.45f, 0.05f, "FOR WATCHING");

    glColor3f(1, 0.5f, 0.8f);
    printText(-0.35f, -0.20f, "MAGIC SHOW");
}

// Display Function
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    // Scene 1: Magician Entry
    if (frame < 167)
    {
        drawStage();

        magicianX = -1.2f + (frame / 167.0f) * 0.75f;

        drawMagician();

        glColor3f(1, 0.8f, 0.1f);
        printText(-0.28f, 0.88f, "WELCOME TO MAGIC SHOW!");
    }

    // Scene 2: Magic Begins
    else if (frame < 334)
    {
        drawStage();

        magicianX = -0.45f;

        drawMagician();
        drawMagicHat();

        glColor3f(1, 0.9f, 0);
        drawMagicStars();

        glColor3f(1, 1, 1);
        printText(-0.25f, 0.88f, "MAGIC IS BEGINNING!");
    }

    // Scene 3: Rabbit Appears
    else if (frame < 601)
    {
        drawStage();

        magicianX = -0.45f;

        drawMagician();
        drawMagicHat();

        float rise = 0;

        if (frame < 480)
            rise = 0.0f;
        else
            rise = ((frame - 480) / 100.0f) * 0.65f;

        if (rise > 0.65f)
            rise = 0.65f;

        drawRabbit(rise);

        glColor3f(1, 0.9f, 0);
        drawMagicStars();

        glColor3f(1, 1, 1);
        printText(-0.28f, 0.88f, "SURPRISE! A RABBIT!");
    }

    // Scene 4: Magic Effects
    else if (frame < 834)
    {
        drawStage();

        magicianX = -0.45f;

        drawMagician();
        drawMagicHat();
        drawRabbit(0.65f);

        drawMagicStars();
        drawBalls();

        glColor3f(1, 0.9f, 0);
        printText(-0.25f, 0.88f, "WOW! AMAZING MAGIC!");
    }

    // Scene 5: Ending
    else
    {
        drawEnding();
    }

    glutSwapBuffers();
}

// Timer Function
void update(int value)
{
    if (frame < 1000)
    {
        frame++;
        glutPostRedisplay();
        glutTimerFunc(30, update, 0);
    }
    else
    {
        glutPostRedisplay();
    }
}

// Initialization
void init()
{
    glClearColor(0.08f, 0.01f, 0.20f, 1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(-1, 1, -1, 1);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// Main Function
int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(1000, 650);

    glutInitWindowPosition(100, 50);

    glutCreateWindow("Complete Magic Show Animation");

    init();

    glutDisplayFunc(display);

    glutTimerFunc(30, update, 0);

    glutMainLoop();

    return 0;
}
