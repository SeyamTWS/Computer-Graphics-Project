
#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <ctime>

const float PI = 3.1415926f;

float px = -2.5f, pz = 0;
float ex = 2.5f, ez = 0;

float playerHP = 100;
float enemyHP = 1200;

float playerJump = 0, enemyJump = 0;
float playerVelocity = 0, enemyVelocity = 0;

int playerAttack = 0;
int enemyAttack = 0;

int playerFrame = 0;
int enemyFrame = 0;

bool playerHit = false;
bool enemyHit = false;

bool playerAir = false;
bool enemyAir = false;

int enemyCooldown = 0;
int enemyDecision = 0;
int gameOver = 0;

float targetX = 2.5f;
float targetZ = 0;

// --------------------------------
// 3D BODY PARTS
// --------------------------------

void ellipsoid(float x, float y, float z,
               float sx, float sy, float sz,
               float r, float g, float b)
{
    glPushMatrix();

    glTranslatef(x, y, z);
    glScalef(sx, sy, sz);

    glColor3f(r, g, b);
    glutSolidSphere(1, 24, 20);

    glPopMatrix();
}

void limb(float x, float y, float z,
          float angle, float length,
          float thickness,
          float r, float g, float b)
{
    glPushMatrix();

    glTranslatef(x, y, z);
    glRotatef(angle, 0, 0, 1);

    glTranslatef(0, -length / 2, 0);

    glScalef(thickness, length / 2, thickness);

    glColor3f(r, g, b);
    glutSolidSphere(1, 20, 16);

    glPopMatrix();
}

// --------------------------------
// FIGHTER MODEL
// --------------------------------

void drawFighter(float x, float z,
                 bool enemy)
{
    float jump = enemy ? enemyJump : playerJump;

    int attack = enemy ? enemyAttack : playerAttack;
    int frame = enemy ? enemyFrame : playerFrame;

    float skinR = 0.72f;
    float skinG = 0.43f;
    float skinB = 0.27f;

    float shirtR = enemy ? 0.75f : 0.05f;
    float shirtG = enemy ? 0.08f : 0.20f;
    float shirtB = enemy ? 0.06f : 0.75f;

    float kickAngle = 0;
    float punchAngle = 0;

    if(attack == 1)
        punchAngle = 90 * sin(frame * PI / 18.0f);

    if(attack == 2 || attack == 3)
        kickAngle = 90 * sin(frame * PI / 18.0f);

    glPushMatrix();

    glTranslatef(x, jump, z);

    // Enemy faces player
    if(enemy)
        glScalef(-1, 1, 1);

    // Head
    ellipsoid(0, 2.05, 0,
              0.27, 0.32, 0.25,
              skinR, skinG, skinB);

    // Hair
    ellipsoid(0, 2.27, 0,
              0.27, 0.14, 0.25,
              0.06, 0.035, 0.02);

    // Neck
    ellipsoid(0, 1.77, 0,
              0.13, 0.17, 0.14,
              skinR, skinG, skinB);

    // Chest
    ellipsoid(0, 1.38, 0,
              0.39, 0.49, 0.23,
              shirtR, shirtG, shirtB);

    // Waist
    ellipsoid(0, 0.99, 0,
              0.30, 0.17, 0.21,
              0.12, 0.12, 0.15);

    // Arms
    limb(-0.42, 1.62, 0,
         -25, 0.58, 0.17,
         skinR, skinG, skinB);

    limb(-0.42, 1.30, 0,
         -15, 0.42, 0.14,
         shirtR, shirtG, shirtB);

    limb(0.42, 1.62, 0,
         punchAngle, 0.72, 0.17,
         skinR, skinG, skinB);

    // Fist
    float rad = punchAngle * PI / 180;

    ellipsoid(
        0.42 + sin(rad) * 0.70,
        1.25 + cos(rad) * 0.70,
        0,
        0.15, 0.14, 0.15,
        0.12, 0.10, 0.09
    );

    // Legs
    limb(-0.19, 0.91, 0,
         0, 0.55, 0.22,
         0.12, 0.12, 0.16);

    limb(-0.19, 0.57, 0,
         0, 0.42, 0.17,
         0.12, 0.12, 0.16);

    limb(0.19, 0.91, 0,
         kickAngle, 0.78, 0.22,
         0.12, 0.12, 0.16);

    // Kicking foot
    float kr = kickAngle * PI / 180;

    float footX = 0.19 + sin(kr) * 0.78;
    float footY = 0.91 - cos(kr) * 0.78;

    ellipsoid(footX + 0.10, footY - 0.10, 0,
              0.23, 0.12, 0.17,
              0.035, 0.035, 0.04);

    glPopMatrix();
}

// --------------------------------
// FLOOR AND ARENA
// --------------------------------

void arena()
{
    // Floor
    glColor3f(0.16, 0.16, 0.19);

    glBegin(GL_QUADS);
    glVertex3f(-9, 0, -6);
    glVertex3f(9, 0, -6);
    glVertex3f(9, 0, 6);
    glVertex3f(-9, 0, 6);
    glEnd();

    // Floor grid
    glDisable(GL_LIGHTING);

    glColor3f(0.28, 0.28, 0.32);

    glBegin(GL_LINES);

    for(int i = -8; i <= 8; i++)
    {
        glVertex3f(i, 0.01, -5);
        glVertex3f(i, 0.01, 5);
    }

    for(int i = -5; i <= 5; i++)
    {
        glVertex3f(-8, 0.01, i);
        glVertex3f(8, 0.01, i);
    }

    glEnd();

    glEnable(GL_LIGHTING);

    // Back wall
    glPushMatrix();
    glTranslatef(0, 3, -5.5);
    glColor3f(0.08, 0.08, 0.13);
    glScalef(18, 6, 0.4);
    glutSolidCube(1);
    glPopMatrix();

    // Arena pillars
    glPushMatrix();
    glTranslatef(-8, 2, -4);
    glColor3f(0.65, 0.06, 0.06);
    glScalef(0.5, 4, 0.5);
    glutSolidCube(1);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(8, 2, -4);
    glColor3f(0.65, 0.06, 0.06);
    glScalef(0.5, 4, 0.5);
    glutSolidCube(1);
    glPopMatrix();
}

// --------------------------------
// SHADOW
// --------------------------------

void drawShadow(float x, float z)
{
    glPushMatrix();

    glDisable(GL_LIGHTING);

    glTranslatef(x, 0.02, z);
    glScalef(0.65, 0.01, 0.35);

    glColor4f(0.04, 0.04, 0.04, 1);

    glutSolidSphere(1, 20, 12);

    glEnable(GL_LIGHTING);

    glPopMatrix();
}

// --------------------------------
// TEXT
// --------------------------------

void drawText(float x, float y, const char* str)
{
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();

    glLoadIdentity();
    gluOrtho2D(0, 1000, 0, 600);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();

    glLoadIdentity();

    glDisable(GL_LIGHTING);

    glColor3f(1, 1, 1);
    glRasterPos2f(x, y);

    for(int i = 0; str[i]; i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, str[i]);

    glEnable(GL_LIGHTING);

    glPopMatrix();

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();

    glMatrixMode(GL_MODELVIEW);
}

// --------------------------------
// HEALTH BAR
// --------------------------------

void healthBar(float x, float y,
               float hp, float maxHP,
               bool reverse)
{
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();

    glLoadIdentity();
    gluOrtho2D(0, 1000, 0, 600);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();

    glLoadIdentity();

    glDisable(GL_LIGHTING);

    // Background
    glColor3f(0.25, 0.04, 0.04);

    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + 350, y);
    glVertex2f(x + 350, y + 24);
    glVertex2f(x, y + 24);
    glEnd();

    float width = 350 * hp / maxHP;

    if(hp > maxHP * 0.5)
        glColor3f(0.1, 0.85, 0.15);
    else if(hp > maxHP * 0.2)
        glColor3f(1, 0.65, 0.05);
    else
        glColor3f(0.95, 0.05, 0.05);

    glBegin(GL_QUADS);

    if(reverse)
    {
        glVertex2f(x + 350 - width, y);
        glVertex2f(x + 350, y);
        glVertex2f(x + 350, y + 24);
        glVertex2f(x + 350 - width, y + 24);
    }
    else
    {
        glVertex2f(x, y);
        glVertex2f(x + width, y);
        glVertex2f(x + width, y + 24);
        glVertex2f(x, y + 24);
    }

    glEnd();

    glEnable(GL_LIGHTING);

    glPopMatrix();

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();

    glMatrixMode(GL_MODELVIEW);
}

// --------------------------------
// ATTACK HIT DETECTION
// --------------------------------

bool playerInRange(float range)
{
    return fabs(px - ex) < range &&
           fabs(pz - ez) < 1.0f &&
           fabs(playerJump - enemyJump) < 1.4f;
}

bool enemyInRange(float range)
{
    return fabs(px - ex) < range &&
           fabs(pz - ez) < 1.0f &&
           fabs(playerJump - enemyJump) < 1.4f;
}

// --------------------------------
// PLAYER ATTACK
// --------------------------------

void startPlayerAttack(int type)
{
    if(gameOver || playerAttack != 0)
        return;

    if(type == 3 && !playerAir)
        return;

    playerAttack = type;
    playerFrame = 0;
    playerHit = false;
}

// --------------------------------
// RESET
// --------------------------------

void resetGame()
{
    px = -2.5;
    pz = 0;

    ex = 2.5;
    ez = 0;

    playerHP = 100;
    enemyHP = 1200;

    playerJump = 0;
    enemyJump = 0;

    playerVelocity = 0;
    enemyVelocity = 0;

    playerAttack = 0;
    enemyAttack = 0;

    playerFrame = 0;
    enemyFrame = 0;

    playerHit = false;
    enemyHit = false;

    playerAir = false;
    enemyAir = false;

    enemyCooldown = 0;
    enemyDecision = 0;

    targetX = 2.5;
    targetZ = 0;

    gameOver = 0;
}

// --------------------------------
// KEYBOARD
// --------------------------------

void keyboard(unsigned char key, int x, int y)
{
    if(key == 27)
        exit(0);

    if(key == 'r' || key == 'R')
    {
        resetGame();
        return;
    }

    if(gameOver)
        return;

    if(key == 'w' || key == 'W')
        pz -= 0.25;

    if(key == 's' || key == 'S')
        pz += 0.25;

    if(key == 'a' || key == 'A')
        px -= 0.25;

    if(key == 'd' || key == 'D')
        px += 0.25;

    if(key == ' ' && !playerAir)
    {
        playerAir = true;
        playerVelocity = 0.23;
    }

    if(key == 'k' || key == 'K')
    {
        if(playerAir)
            startPlayerAttack(3);
        else
            startPlayerAttack(2);
    }

    if(key == 13)
        startPlayerAttack(1);

    if(px < -7) px = -7;
    if(px > 7) px = 7;

    if(pz < -3) pz = -3;
    if(pz > 3) pz = 3;

    glutPostRedisplay();
}

// --------------------------------
// DAMAGE TIMING
// --------------------------------

void processPlayerHit()
{
    if(playerHit)
        return;

    // Attack connects only during strike frames
    if(playerFrame < 7 || playerFrame > 12)
        return;

    float range = 1.2;

    if(playerAttack == 2)
        range = 1.65;

    if(playerAttack == 3)
        range = 2.0;

    if(playerInRange(range))
    {
        if(playerAttack == 1)
            enemyHP -= 120;

        if(playerAttack == 2)
            enemyHP -= 100;

        if(playerAttack == 3)
            enemyHP -= 240;

        if(enemyHP < 0)
            enemyHP = 0;

        playerHit = true;

        if(enemyHP <= 0)
            gameOver = 1;
    }
}

// --------------------------------
// ENEMY AI
// --------------------------------

void enemyAI()
{
    if(enemyCooldown > 0)
        enemyCooldown--;

    if(enemyDecision > 0)
        enemyDecision--;

    // Random decisions
    if(enemyDecision == 0)
    {
        int action = rand() % 5;

        if(action == 0)
        {
            targetX = px + 1.1;
            targetZ = pz;
        }
        else if(action == 1)
        {
            targetX = px + 2.0;
            targetZ = pz + 0.7;
        }
        else if(action == 2)
        {
            targetX = px + 1.0;
            targetZ = pz - 0.7;
        }
        else if(action == 3)
        {
            targetX = ex + 1.0;
        }
        else
        {
            targetX = ex - 1.0;
        }

        // Independent enemy jump
        if(rand() % 10 == 0 && !enemyAir)
        {
            enemyAir = true;
            enemyVelocity = 0.19;
        }

        enemyDecision = 35 + rand() % 50;
    }

    // Enemy movement
    if(ex > targetX + 0.1)
        ex -= 0.035;

    if(ex < targetX - 0.1)
        ex += 0.035;

    if(ez > targetZ + 0.1)
        ez -= 0.025;

    if(ez < targetZ - 0.1)
        ez += 0.025;

    // Enemy attack
    if(enemyCooldown == 0 &&
       enemyAttack == 0 &&
       enemyInRange(1.5))
    {
        enemyAttack = (rand() % 2) + 1;
        enemyFrame = 0;
        enemyHit = false;

        enemyCooldown = 65 + rand() % 40;
    }
}

// --------------------------------
// ENEMY HIT DETECTION
// --------------------------------

void processEnemyHit()
{
    if(enemyHit)
        return;

    if(enemyFrame < 7 || enemyFrame > 12)
        return;

    if(enemyInRange(1.5))
    {
        playerHP -= 5;

        if(playerHP < 0)
            playerHP = 0;

        enemyHit = true;

        if(playerHP <= 0)
            gameOver = 2;
    }
}

// --------------------------------
// UPDATE ANIMATION
// --------------------------------

void update(int value)
{
    if(!gameOver)
    {
        // Player jump
        if(playerAir)
        {
            playerJump += playerVelocity;
            playerVelocity -= 0.012;

            if(playerJump <= 0)
            {
                playerJump = 0;
                playerVelocity = 0;
                playerAir = false;
            }
        }

        // Enemy jump is independent
        if(enemyAir)
        {
            enemyJump += enemyVelocity;
            enemyVelocity -= 0.012;

            if(enemyJump <= 0)
            {
                enemyJump = 0;
                enemyVelocity = 0;
                enemyAir = false;
            }
        }

        // Player attack animation
        if(playerAttack != 0)
        {
            playerFrame++;

            processPlayerHit();

            if(playerFrame >= 20)
            {
                playerAttack = 0;
                playerFrame = 0;
                playerHit = false;
            }
        }

        // Enemy attack animation
        if(enemyAttack != 0)
        {
            enemyFrame++;

            processEnemyHit();

            if(enemyFrame >= 20)
            {
                enemyAttack = 0;
                enemyFrame = 0;
                enemyHit = false;
            }
        }

        enemyAI();
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

// --------------------------------
// DISPLAY
// --------------------------------

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(
        0, 7, 13,
        0, 1, 0,
        0, 1, 0
    );

    arena();

    drawShadow(px, pz);
    drawShadow(ex, ez);

    // Player
    drawFighter(px, pz, false);

    // Opponent
    drawFighter(ex, ez, true);

    // Health bars
    healthBar(50, 540, playerHP, 100, false);
    healthBar(600, 540, enemyHP, 1200, true);

    drawText(50, 570, "PLAYER");
    drawText(600, 570, "OPPONENT");

    drawText(405, 570, "STREET FIGHTER 3D");

    drawText(50, 35,
        "W/S: Forward/Back  A/D: Left/Right");

    drawText(50, 10,
        "SPACE: Jump  K: Kick  ENTER: Punch");

    drawText(700, 35,
        "SPACE + K: Jump Kick");

    drawText(850, 10, "R: Restart");

    if(gameOver == 1)
        drawText(430, 300, "YOU WIN!");

    if(gameOver == 2)
        drawText(390, 300, "GAME OVER! ENEMY WINS");

    glutSwapBuffers();
}

// --------------------------------
// INITIALIZATION
// --------------------------------

void init()
{
    glClearColor(0.035, 0.035, 0.07, 1);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);

    glColorMaterial(
        GL_FRONT_AND_BACK,
        GL_AMBIENT_AND_DIFFUSE
    );

    GLfloat lightPos[] = {0, 8, 5, 1};
    GLfloat ambient[] = {0.35, 0.35, 0.35, 1};
    GLfloat diffuse[] = {1, 1, 1, 1};

    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(55, 1000.0 / 600.0, 0.1, 100);

    glMatrixMode(GL_MODELVIEW);
}

// --------------------------------
// MAIN
// --------------------------------

int main(int argc, char** argv)
{
    srand(time(0));

    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE |
        GLUT_RGB |
        GLUT_DEPTH
    );

    glutInitWindowSize(1000, 600);
    glutInitWindowPosition(100, 50);

    glutCreateWindow("STREET FIGHTER 3D");

    init();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);

    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}
