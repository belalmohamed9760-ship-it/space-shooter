

#include <GL/freeglut.h>
#include <cstdlib>
#include <ctime>
#include <cstdio>

// ---------------- Game constants ----------------
const int MAX_BULLETS = 20;
const int MAX_ENEMIES = 8;
const int MAX_STARS = 60;

// ---------------- Game state ----------------
float playerX = 0.0f;
const float playerY = -8.0f;
bool moveLeft = false, moveRight = false;

float bulletX[MAX_BULLETS], bulletY[MAX_BULLETS];
bool  bulletActive[MAX_BULLETS];

float enemyX[MAX_ENEMIES], enemyY[MAX_ENEMIES];
bool  enemyActive[MAX_ENEMIES];

float starX[MAX_STARS], starY[MAX_STARS];

int score = 0;
int lives = 3;
bool gameOver = false;
int spawnCounter = 0;
float enemySpeed = 0.06f;

// ---------------- Helpers ----------------
float randomFloat(float a, float b)
{
	return a + (b - a) * (rand() / (float)RAND_MAX);
}

void drawText(float x, float y, const char* text)
{
	glRasterPos2f(x, y);
	for (const char* c = text; *c != '\0'; c++)
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
}

void resetGame()
{
	playerX = 0.0f;
	score = 0;
	lives = 3;
	gameOver = false;
	enemySpeed = 0.06f;
	spawnCounter = 0;
	for (int i = 0; i < MAX_BULLETS; i++) bulletActive[i] = false;
	for (int i = 0; i < MAX_ENEMIES; i++) enemyActive[i] = false;
}

void shoot()
{
	for (int i = 0; i < MAX_BULLETS; i++)
	{
		if (!bulletActive[i])
		{
			bulletActive[i] = true;
			bulletX[i] = playerX;
			bulletY[i] = playerY + 1.2f;
			break;
		}
	}
}

void spawnEnemy()
{
	for (int i = 0; i < MAX_ENEMIES; i++)
	{
		if (!enemyActive[i])
		{
			enemyActive[i] = true;
			enemyX[i] = randomFloat(-9.0f, 9.0f);
			enemyY[i] = 11.0f;
			break;
		}
	}
}

// ---------------- Drawing ----------------
void drawPlayer()
{
	glPushMatrix();
	glTranslatef(playerX, playerY, 0.0f);

	// body (triangle)
	glColor3f(0.0f, 1.0f, 1.0f);
	glBegin(GL_TRIANGLES);
	glVertex2f(0.0f, 1.2f);
	glVertex2f(-0.8f, -0.8f);
	glVertex2f(0.8f, -0.8f);
	glEnd();

	// wings (two small quads)
	glColor3f(0.0f, 0.5f, 1.0f);
	glBegin(GL_QUADS);
	glVertex2f(-1.2f, -0.8f);
	glVertex2f(-0.6f, -0.8f);
	glVertex2f(-0.6f, 0.0f);
	glVertex2f(-1.2f, -0.4f);

	glVertex2f(1.2f, -0.8f);
	glVertex2f(0.6f, -0.8f);
	glVertex2f(0.6f, 0.0f);
	glVertex2f(1.2f, -0.4f);
	glEnd();

	glPopMatrix();
}

void drawEnemy(float x, float y)
{
	glPushMatrix();
	glTranslatef(x, y, 0.0f);

	// body (polygon)
	glColor3f(1.0f, 0.0f, 0.0f);
	glBegin(GL_POLYGON);
	glVertex2f(-0.8f, 0.4f);
	glVertex2f(0.8f, 0.4f);
	glVertex2f(1.0f, 0.0f);
	glVertex2f(0.0f, -0.8f);
	glVertex2f(-1.0f, 0.0f);
	glEnd();

	// cockpit
	glColor3f(1.0f, 1.0f, 0.0f);
	glBegin(GL_TRIANGLES);
	glVertex2f(-0.3f, 0.2f);
	glVertex2f(0.3f, 0.2f);
	glVertex2f(0.0f, -0.3f);
	glEnd();

	glPopMatrix();
}

void drawBullet(float x, float y)
{
	glColor3f(1.0f, 1.0f, 0.0f);
	glBegin(GL_QUADS);
	glVertex2f(x - 0.1f, y - 0.4f);
	glVertex2f(x + 0.1f, y - 0.4f);
	glVertex2f(x + 0.1f, y + 0.4f);
	glVertex2f(x - 0.1f, y + 0.4f);
	glEnd();
}

void display()
{
	glClear(GL_COLOR_BUFFER_BIT);

	// stars
	glColor3f(1.0f, 1.0f, 1.0f);
	glPointSize(2);
	glBegin(GL_POINTS);
	for (int i = 0; i < MAX_STARS; i++)
		glVertex2f(starX[i], starY[i]);
	glEnd();

	if (!gameOver)
	{
		drawPlayer();

		for (int i = 0; i < MAX_BULLETS; i++)
			if (bulletActive[i]) drawBullet(bulletX[i], bulletY[i]);

		for (int i = 0; i < MAX_ENEMIES; i++)
			if (enemyActive[i]) drawEnemy(enemyX[i], enemyY[i]);
	}

	// HUD
	char buffer[50];
	glColor3f(1.0f, 1.0f, 1.0f);
	sprintf_s(buffer, "Score: %d", score);
	drawText(-9.5f, 9.0f, buffer);
	sprintf_s(buffer, "Lives: %d", lives);
	drawText(6.0f, 9.0f, buffer);

	if (gameOver)
	{
		glColor3f(1.0f, 0.3f, 0.3f);
		drawText(-2.0f, 1.0f, "GAME OVER");
		glColor3f(1.0f, 1.0f, 1.0f);
		sprintf_s(buffer, "Final Score: %d", score);
		drawText(-2.5f, -0.5f, buffer);
		drawText(-3.5f, -2.0f, "Press R to restart");
	}

	glutSwapBuffers();
}

// ---------------- Animation (timer) ----------------
void TimerFunction(int value)
{
	// scroll the stars
	for (int i = 0; i < MAX_STARS; i++)
	{
		starY[i] -= 0.05f;
		if (starY[i] < -10.0f)
		{
			starY[i] = 10.0f;
			starX[i] = randomFloat(-10.0f, 10.0f);
		}
	}

	if (!gameOver)
	{
		// move player
		if (moveLeft && playerX > -9.0f)  playerX -= 0.2f;
		if (moveRight && playerX < 9.0f)  playerX += 0.2f;

		// move bullets
		for (int i = 0; i < MAX_BULLETS; i++)
		{
			if (bulletActive[i])
			{
				bulletY[i] += 0.4f;
				if (bulletY[i] > 10.5f) bulletActive[i] = false;
			}
		}

		// spawn enemies
		spawnCounter++;
		if (spawnCounter >= 40)
		{
			spawnEnemy();
			spawnCounter = 0;
		}

		// move enemies + collisions
		for (int i = 0; i < MAX_ENEMIES; i++)
		{
			if (!enemyActive[i]) continue;

			enemyY[i] -= enemySpeed;

			// bullet hits enemy
			for (int j = 0; j < MAX_BULLETS; j++)
			{
				if (bulletActive[j] &&
					bulletX[j] > enemyX[i] - 1.0f && bulletX[j] < enemyX[i] + 1.0f &&
					bulletY[j] > enemyY[i] - 0.8f && bulletY[j] < enemyY[i] + 0.8f)
				{
					bulletActive[j] = false;
					enemyActive[i] = false;
					score += 10;
					if (score % 100 == 0) enemySpeed += 0.015f; // harder
					break;
				}
			}
			if (!enemyActive[i]) continue;

			// enemy hits player
			if (enemyX[i] > playerX - 1.2f && enemyX[i] < playerX + 1.2f &&
				enemyY[i] > playerY - 1.0f && enemyY[i] < playerY + 1.2f)
			{
				enemyActive[i] = false;
				lives--;
			}
			// enemy reaches the bottom
			else if (enemyY[i] < -10.5f)
			{
				enemyActive[i] = false;
				lives--;
			}
		}

		if (lives <= 0) gameOver = true;
	}

	glutPostRedisplay();
	glutTimerFunc(1000 / 60, TimerFunction, 0);
}

// ---------------- Input ----------------
void keyboard(unsigned char key, int x, int y)
{
	if (key == 27) exit(0);                       // ESC
	if (key == ' ' && !gameOver) shoot();         // Space
	if ((key == 'r' || key == 'R') && gameOver) resetGame();
	if (key == 'a' || key == 'A') moveLeft = true;
	if (key == 'd' || key == 'D') moveRight = true;
}

void keyboardUp(unsigned char key, int x, int y)
{
	if (key == 'a' || key == 'A') moveLeft = false;
	if (key == 'd' || key == 'D') moveRight = false;
}

void specialKeys(int key, int x, int y)
{
	if (key == GLUT_KEY_LEFT)  moveLeft = true;
	if (key == GLUT_KEY_RIGHT) moveRight = true;
}

void specialKeysUp(int key, int x, int y)
{
	if (key == GLUT_KEY_LEFT)  moveLeft = false;
	if (key == GLUT_KEY_RIGHT) moveRight = false;
}

// ---------------- Init + main ----------------
void init()
{
	glClearColor(0.0f, 0.0f, 0.1f, 1.0f);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(-10, 10, -10, 10);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	srand((unsigned int)time(NULL));
	for (int i = 0; i < MAX_STARS; i++)
	{
		starX[i] = randomFloat(-10.0f, 10.0f);
		starY[i] = randomFloat(-10.0f, 10.0f);
	}
	resetGame();
}

int main(int argc, char* argv[])
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
	glutInitWindowPosition(200, 50);
	glutInitWindowSize(600, 600);
	glutCreateWindow("Space Shooter");
	init();

	glutDisplayFunc(display);
	glutKeyboardFunc(keyboard);
	glutKeyboardUpFunc(keyboardUp);
	glutSpecialFunc(specialKeys);
	glutSpecialUpFunc(specialKeysUp);
	glutIgnoreKeyRepeat(1);

	glutTimerFunc(1000 / 60, TimerFunction, 0);
	glutMainLoop();
	return 0;
}