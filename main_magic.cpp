
#include <GL/glut.h>
#include <cmath>
#include <cstdlib>

// Animation control
int frame = 0;
int playing = 1;

const int sceneLength = 120;
const int totalFrames = 840;

// ---------- Basic Drawing Functions ----------

void circle(float x, float y, float r)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);

    for (int i = 0; i <= 100; i++)
    {
        float angle = 2.0f * 3.14159f * i / 100;
        glVertex2f(x + cos(angle) * r,
                   y + sin(angle) * r);
    }

    glEnd();
}

void rectangle(float x1, float y1, float x2, float y2)
{
    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

void line(float x1, float y1, float x2, float y2)
{
    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glEnd();
}

void writeText(float x, float y, const char* text)
{
    glRasterPos2f(x, y);

    for (int i = 0; text[i] != '\0'; i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
}

void star(float x, float y, float r)
{
    glColor3f(1.0f, 0.85f, 0.1f);

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);

    for (int i = 0; i <= 10; i++)
    {
        float angle = i * 3.14159f / 5.0f;
        float radius = (i % 2 == 0) ? r : r * 0.4f;

        glVertex2f(x + cos(angle) * radius,
                   y + sin(angle) * radius);
    }

    glEnd();
}

// ---------- Background ----------

void drawBackground()
{
    glClearColor(0.04f, 0.02f, 0.12f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // Theater wall
    glColor3f(0.12f, 0.04f, 0.18f);
    rectangle(-1.4f, -1.0f, 1.4f, 1.0f);

    // Stage
    glColor3f(0.35f, 0.12f, 0.08f);
    rectangle(-1.15f, -0.45f, 1.15f, 0.75f);

    // Stage floor
    glColor3f(0.65f, 0.32f, 0.12f);
    rectangle(-1.2f, -0.55f, 1.2f, -0.45f);
}

// ---------- Audience ----------

void drawPerson(float x, float y, int clap)
{
    // Body
    glColor3f(0.1f, 0.35f, 0.85f);
    rectangle(x - 0.07f, y - 0.19f,
              x + 0.07f, y);

    // Head
    glColor3f(1.0f, 0.72f, 0.48f);
    circle(x, y + 0.09f, 0.065f);

    // Eyes
    glColor3f(0.0f, 0.0f, 0.0f);
    circle(x - 0.02f, y + 0.10f, 0.008f);
    circle(x + 0.02f, y + 0.10f, 0.008f);

    // Arms
    float movement = clap ? fabs(sin(frame * 0.25f)) * 0.08f : 0.0f;

    glColor3f(1.0f, 0.72f, 0.48f);

    line(x - 0.06f, y - 0.03f,
         x - 0.13f + movement, y + 0.02f);

    line(x + 0.06f, y - 0.03f,
         x + 0.13f - movement, y + 0.02f);
}

void drawAudience(int clap)
{
    float positions[] = {
        -0.95f, -0.70f, -0.45f, -0.20f,
         0.20f,  0.45f,  0.70f,  0.95f
    };

    for (int i = 0; i < 8; i++)
    {
        drawPerson(positions[i], -0.67f, clap);
    }

    for (int i = 0; i < 8; i++)
    {
        drawPerson(positions[i], -0.88f, clap);
    }
}

// ---------- Curtains ----------

void drawCurtains(float opening)
{
    glColor3f(0.75f, 0.02f, 0.08f);

    rectangle(-1.25f, -0.48f,
              -0.15f - opening, 0.88f);

    rectangle(0.15f + opening, -0.48f,
              1.25f, 0.88f);

    // Curtain decoration
    glColor3f(1.0f, 0.65f, 0.1f);

    for (int i = 0; i < 5; i++)
    {
        float x = -1.15f + i * 0.2f;
        line(x, 0.85f, x, 0.65f);
    }
}

// ---------- Spotlight ----------

void drawSpotlight()
{
    glColor3f(0.8f, 0.75f, 0.3f);

    glBegin(GL_TRIANGLES);
    glVertex2f(-0.2f, 0.85f);
    glVertex2f(0.2f, 0.85f);
    glVertex2f(0.0f, -0.45f);
    glEnd();
}

// ---------- Magician ----------

void drawMagician(int waving)
{
    // Legs
    glColor3f(0.05f, 0.05f, 0.12f);
    rectangle(-0.13f, -0.45f, -0.04f, -0.25f);
    rectangle(0.04f, -0.45f, 0.13f, -0.25f);

    // Shoes
    glColor3f(0.0f, 0.0f, 0.0f);
    rectangle(-0.17f, -0.47f, -0.02f, -0.43f);
    rectangle(0.02f, -0.47f, 0.17f, -0.43f);

    // Body
    glColor3f(0.05f, 0.05f, 0.15f);
    rectangle(-0.18f, -0.25f, 0.18f, 0.25f);

    // Shirt
    glColor3f(0.9f, 0.9f, 0.9f);
    rectangle(-0.06f, -0.22f, 0.06f, 0.20f);

    // Face
    glColor3f(1.0f, 0.72f, 0.48f);
    circle(0.0f, 0.37f, 0.13f);

    // Eyes
    glColor3f(0.0f, 0.0f, 0.0f);
    circle(-0.045f, 0.39f, 0.012f);
    circle(0.045f, 0.39f, 0.012f);

    // Hat
    glColor3f(0.02f, 0.02f, 0.02f);
    rectangle(-0.16f, 0.49f, 0.16f, 0.54f);
    rectangle(-0.10f, 0.54f, 0.10f, 0.72f);

    glColor3f(1.0f, 0.8f, 0.0f);
    rectangle(-0.10f, 0.54f, 0.10f, 0.58f);

    // Arms
    glColor3f(0.05f, 0.05f, 0.15f);

    float armY = waving ? sin(frame * 0.15f) * 0.12f : 0.0f;

    line(-0.16f, 0.15f, -0.30f, 0.00f);
    line(0.16f, 0.15f, 0.30f, 0.18f + armY);

    // Hands
    glColor3f(1.0f, 0.72f, 0.48f);
    circle(-0.30f, 0.00f, 0.04f);
    circle(0.30f, 0.18f + armY, 0.04f);

    // Magic wand
    glColor3f(1.0f, 1.0f, 1.0f);
    line(0.30f, 0.18f + armY,
         0.45f, 0.40f + armY);
}

// ---------- Magic Hat ----------

void drawMagicHat()
{
    glColor3f(0.02f, 0.02f, 0.02f);

    rectangle(0.45f, -0.12f, 0.82f, -0.05f);
    rectangle(0.52f, -0.05f, 0.75f, 0.22f);

    glColor3f(1.0f, 0.8f, 0.0f);
    rectangle(0.52f, 0.00f, 0.75f, 0.05f);
}

// ---------- Rabbit ----------

void drawRabbit(float rise)
{
    float y = -0.02f + rise;

    // Ears
    glColor3f(1.0f, 1.0f, 1.0f);
    rectangle(0.58f, y + 0.13f, 0.63f, y + 0.38f);
    rectangle(0.68f, y + 0.13f, 0.73f, y + 0.38f);

    // Body
    circle(0.66f, y, 0.12f);

    // Head
    circle(0.66f, y + 0.13f, 0.09f);

    // Eyes
    glColor3f(0.0f, 0.0f, 0.0f);
    circle(0.63f, y + 0.15f, 0.012f);
    circle(0.69f, y + 0.15f, 0.012f);

    // Nose
    glColor3f(1.0f, 0.3f, 0.4f);
    circle(0.66f, y + 0.11f, 0.015f);
}

// ---------- Flowers ----------

void drawFlowers(float grow)
{
    float x = 0.62f;
    float y = -0.35f + grow;

    glColor3f(0.0f, 0.7f, 0.1f);
    line(x, -0.40f, x, y);

    circle(x, y, 0.07f);

    glColor3f(1.0f, 0.2f, 0.5f);
    circle(x - 0.06f, y, 0.035f);
    circle(x + 0.06f, y, 0.035f);
    circle(x, y + 0.06f, 0.035f);
    circle(x, y - 0.06f, 0.035f);

    glColor3f(1.0f, 0.85f, 0.0f);
    circle(x, y, 0.03f);
}

// ---------- Magic Effects ----------

void drawMagicEffects()
{
    for (int i = 0; i < 12; i++)
    {
        float x = -0.9f + (i % 6) * 0.35f;
        float y = 0.35f + sin(frame * 0.08f + i) * 0.18f;

        star(x, y, 0.045f);
    }
}

// ---------- Scene Manager ----------

void drawScene()
{
    drawBackground();

    // Audience remains visible in every scene
    drawAudience(frame >= 720);

    int scene = frame / sceneLength;

    if (scene == 0)
    {
        // Scene 1: Lights off
        glColor3f(0.02f, 0.01f, 0.04f);
        rectangle(-1.2f, -0.45f, 1.2f, 0.75f);

        drawCurtains(0.0f);

        glColor3f(1.0f, 1.0f, 1.0f);
        writeText(-0.40f, 0.15f, "PLEASE WAIT...");
        writeText(-0.55f, 0.05f, "THE MAGIC SHOW WILL START!");
    }

    else if (scene == 1)
    {
        // Scene 2: Lights on and curtain opens
        float opening = (frame - 120) / 120.0f;
        if (opening > 0.9f) opening = 0.9f;

        drawSpotlight();
        drawCurtains(opening);

        glColor3f(1.0f, 0.9f, 0.1f);
        writeText(-0.40f, 0.30f, "WELCOME TO THE SHOW!");
    }

    else if (scene == 2)
    {
        // Scene 3: Magician greets audience
        drawSpotlight();
        drawMagician(1);

        glColor3f(1.0f, 1.0f, 0.2f);
        writeText(-0.25f, 0.60f, "HELLO EVERYONE!");
    }

    else if (scene == 3)
    {
        // Scene 4: First magic trick
        drawSpotlight();
        drawMagician(0);
        drawMagicHat();

        float rise = (frame - 360) / 100.0f;
        if (rise > 0.35f) rise = 0.35f;
        if (rise < 0.0f) rise = 0.0f;

        drawRabbit(rise);
        drawMagicEffects();

        glColor3f(1.0f, 1.0f, 0.2f);
        writeText(-0.25f, 0.60f, "FIRST MAGIC TRICK!");
    }

    else if (scene == 4)
    {
        // Scene 5: Second magic trick
        drawSpotlight();
        drawMagician(1);

        drawFlowers((frame - 480) / 150.0f);

        drawMagicEffects();

        glColor3f(1.0f, 0.8f, 0.1f);
        writeText(-0.28f, 0.60f, "SECOND MAGIC TRICK!");
    }

    else if (scene == 5)
    {
        // Scene 6: Audience clapping
        drawSpotlight();
        drawMagician(1);
        drawMagicEffects();

        glColor3f(1.0f, 0.9f, 0.1f);
        writeText(-0.45f, 0.60f, "THANK YOU EVERYONE!");
        writeText(-0.50f, 0.50f, "GIVE A BIG HAND!");
    }

    else
    {
        // Scene 7: Final scene
        drawSpotlight();
        drawMagician(0);
        drawMagicEffects();

        glColor3f(1.0f, 0.85f, 0.0f);
        writeText(-0.35f, 0.60f, "THE END!");

        glColor3f(1.0f, 1.0f, 1.0f);
        writeText(-0.50f, 0.48f, "THANK YOU FOR WATCHING!");
    }

    // Pause indicator
    if (!playing)
    {
        glColor3f(1.0f, 0.3f, 0.2f);
        writeText(-0.13f, -0.02f, "PAUSED");
    }

    glutSwapBuffers();
}

// ---------- Display ----------

void display()
{
    drawScene();
}

// ---------- Animation Timer ----------

void timer(int value)
{
    if (playing)
    {
        frame++;

        if (frame >= totalFrames)
        {
            frame = 0;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(30, timer, 0);
}

// ---------- Keyboard Controls ----------

void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
        case 32: // SPACE
            playing = !playing;
            break;

        case 'p':
        case 'P':
            playing = 0;
            break;

        case 'o':
        case 'O':
            playing = 1;
            break;

        case 'r':
        case 'R':
            frame = 0;
            playing = 1;
            break;

        case '1':
            frame = 0;
            break;

        case '2':
            frame = 120;
            break;

        case '3':
            frame = 240;
            break;

        case '4':
            frame = 360;
            break;

        case '5':
            frame = 480;
            break;

        case '6':
            frame = 600;
            break;

        case '7':
            frame = 720;
            break;

        case 27: // ESC
            exit(0);
            break;
    }

    glutPostRedisplay();
}

// ---------- Arrow Key Controls ----------

void specialKey(int key, int x, int y)
{
    // Arrow keys pause animation and move one frame
    playing = 0;

    if (key == GLUT_KEY_RIGHT && frame < totalFrames - 1)
    {
        frame++;
    }

    if (key == GLUT_KEY_LEFT && frame > 0)
    {
        frame--;
    }

    glutPostRedisplay();
}

// ---------- Initialization ----------

void init()
{
    glClearColor(0.04f, 0.02f, 0.12f, 1.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(-1.4, 1.4, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// ---------- Main Function ----------

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(1200, 750);
    glutInitWindowPosition(100, 50);

    glutCreateWindow("THE GRAND MAGIC SHOW");

    init();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKey);

    glutTimerFunc(30, timer, 0);

    glutMainLoop();

    return 0;
}
