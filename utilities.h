#pragma once
#include "window.h"
#include "WorldLayout.h"


enum class Color
{
    RED, GREEN, BLUE, DARKBLUE, YELLOW, CYAN, MAGENTA, WHITE, BLACK, GRAY, ORANGE, PINK, BROWN, PURPLE, LIME, TEAL, NAVY, MAROON, OLIVE, SILVER, GOLD, HUMAN_SKIN, SAND, DARK_GRAY
};

static void setColor(Color color, float alpha = 1.0f)
{
	switch (color)
	{
		using enum Color;
	case RED:        glColor4f(1.0f, 0.0f, 0.0f,	alpha);    break;
	case GREEN:      glColor4f(0.0f, 1.0f, 0.0f,	alpha);    break;
	case BLUE:       glColor4f(0.0f, 0.0f, 1.0f,	alpha);    break;
	case DARKBLUE:   glColor4f(0.0f, 0.0f, 0.3f,	alpha);    break;
	case YELLOW:     glColor4f(1.0f, 1.0f, 0.0f,	alpha);    break;
	case CYAN:       glColor4f(0.0f, 1.0f, 1.0f,	alpha);    break;
	case MAGENTA:    glColor4f(1.0f, 0.0f, 1.0f,	alpha);    break;
	case WHITE:      glColor4f(1.0f, 1.0f, 1.0f,	alpha);    break;
	case BLACK:      glColor4f(0.0f, 0.0f, 0.0f,	alpha);    break;
	case GRAY:       glColor4f(0.5f, 0.5f, 0.5f,	alpha);    break;
	case ORANGE:     glColor4f(1.0f, 0.5f, 0.0f,	alpha);    break;
	case PINK:       glColor4f(1.0f, 0.5f, 0.9f,	alpha);    break;
	case BROWN:      glColor4f(0.6f, 0.3f, 0.0f,	alpha);    break;
	case PURPLE:     glColor4f(0.5f, 0.0f, 0.5f,	alpha);    break;
	case LIME:       glColor4f(0.0f, 1.0f, 0.0f,	alpha);    break;
	case TEAL:       glColor4f(0.0f, 0.5f, 0.5f,	alpha);    break;
	case NAVY:       glColor4f(0.0f, 0.0f, 0.5f,	alpha);    break;
	case MAROON:     glColor4f(0.5f, 0.0f, 0.0f,	alpha);    break;
	case OLIVE:      glColor4f(0.5f, 0.5f, 0.0f,	alpha);    break;
	case SILVER:     glColor4f(0.75f, 0.75f, 0.75f, alpha);    break;
	case GOLD:       glColor4f(1.0f, 0.84f, 0.0f,   alpha);    break;
	case SAND:       glColor4f(0.90f, 0.78f, 0.48f, alpha);    break;
	case DARK_GRAY:  glColor4f(0.24f, 0.26f, 0.28f, alpha);    break;
	case HUMAN_SKIN: glColor4f(1.0f, 0.8f, 0.6f,    alpha);    break;
	default:		 glColor4f(1.0f, 1.0f, 1.0f,    alpha);    break;
	}
}

static void DrawFloorQuad(float x0, float x1, float z0, float z1, Color color)
{
	setColor(color);
	glBegin(GL_QUADS);
	glVertex3f(x0, WorldLayout::VisibleFloorY, z0);
	glVertex3f(x1, WorldLayout::VisibleFloorY, z0);
	glVertex3f(x1, WorldLayout::VisibleFloorY, z1);
	glVertex3f(x0, WorldLayout::VisibleFloorY, z1);
	glEnd();
}

// a box with side 1 around (0, 0, 0)
static void DrawBox()
{
	glBegin(GL_QUADS);
	glTexCoord2f(0, 0); glVertex3f(-0.5f, -0.5f, 0.5f); glTexCoord2f(1, 0); glVertex3f(0.5f, -0.5f, 0.5f);
	glTexCoord2f(1, 1); glVertex3f(0.5f, 0.5f, 0.5f); glTexCoord2f(0, 1); glVertex3f(-0.5f, 0.5f, 0.5f);
	glTexCoord2f(0, 0); glVertex3f(0.5f, -0.5f, -0.5f); glTexCoord2f(1, 0); glVertex3f(-0.5f, -0.5f, -0.5f);
	glTexCoord2f(1, 1); glVertex3f(-0.5f, 0.5f, -0.5f); glTexCoord2f(0, 1); glVertex3f(0.5f, 0.5f, -0.5f);
	glTexCoord2f(0, 0); glVertex3f(0.5f, -0.5f, 0.5f); glTexCoord2f(1, 0); glVertex3f(0.5f, -0.5f, -0.5f);
	glTexCoord2f(1, 1); glVertex3f(0.5f, 0.5f, -0.5f); glTexCoord2f(0, 1); glVertex3f(0.5f, 0.5f, 0.5f);
	glTexCoord2f(0, 0); glVertex3f(-0.5f, -0.5f, -0.5f); glTexCoord2f(1, 0); glVertex3f(-0.5f, -0.5f, 0.5f);
	glTexCoord2f(1, 1); glVertex3f(-0.5f, 0.5f, 0.5f); glTexCoord2f(0, 1); glVertex3f(-0.5f, 0.5f, -0.5f);
	glTexCoord2f(0, 0); glVertex3f(-0.5f, 0.5f, 0.5f); glTexCoord2f(1, 0); glVertex3f(0.5f, 0.5f, 0.5f);
	glTexCoord2f(1, 1); glVertex3f(0.5f, 0.5f, -0.5f); glTexCoord2f(0, 1); glVertex3f(-0.5f, 0.5f, -0.5f);
	glEnd();
}

static void Draw_Cubic(float w, float h, float d)
{
	float x = w / 2;
	float y = h / 2;
	float z = d / 2;
	glBegin(GL_QUADS);
	glNormal3f(0, 0, 1);  glVertex3f(-x, -y, z); glVertex3f(x, -y, z); glVertex3f(x, y, z); glVertex3f(-x, y, z);
	glNormal3f(0, 0, -1); glVertex3f(-x, -y, -z); glVertex3f(-x, y, -z); glVertex3f(x, y, -z); glVertex3f(x, -y, -z);
	glNormal3f(1, 0, 0);  glVertex3f(x, -y, -z); glVertex3f(x, y, -z); glVertex3f(x, y, z); glVertex3f(x, -y, z);
	glNormal3f(-1, 0, 0); glVertex3f(-x, -y, -z); glVertex3f(-x, -y, z); glVertex3f(-x, y, z); glVertex3f(-x, y, -z);
	glNormal3f(0, 1, 0);  glVertex3f(-x, y, -z); glVertex3f(-x, y, z); glVertex3f(x, y, z); glVertex3f(x, y, -z);
	glNormal3f(0, -1, 0); glVertex3f(-x, -y, -z); glVertex3f(x, -y, -z); glVertex3f(x, -y, z); glVertex3f(-x, -y, z);
	glEnd();
}

void DrawSphere(float radius)
{
	GLUquadric* q = gluNewQuadric();
	gluSphere(q, radius, 32, 32);
	gluDeleteQuadric(q);
}

GLuint fontBase = 0; // Stores our OpenGL font display lists

// 1. Builds the Windows font (runs automatically the first time you draw text)
void InitFont(int size = 24, const char* fontName = "Arial")
{
	fontBase = glGenLists(96); // Create storage for 96 ASCII characters
	HFONT font = CreateFontA(
		-size, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
		ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
		ANTIALIASED_QUALITY, FF_DONTCARE | DEFAULT_PITCH, fontName
	);
	auto oldFont = (HFONT)SelectObject(hDC, font);
	wglUseFontBitmapsA(hDC, 32, 96, fontBase); // Convert characters 32..127 to OpenGL lists
	SelectObject(hDC, oldFont);
	DeleteObject(font);
}

// 2. Draws 2D text at screen pixel coordinates (x, y)
//    (0, 0) is the bottom-left corner of the 640x480 window
void DrawText2D(float x, float y, const char* text, float r = 1.0f, float g = 1.0f, float b = 1.0f)
{
	if (fontBase == 0) InitFont(); // Auto-initialize on first call

	// Save current matrices & attributes
	glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
	glDisable(GL_TEXTURE_2D); // Prevent active textures from tinting the text
	glDisable(GL_DEPTH_TEST); // Keep text on top of 3D objects

	// Switch to 2D pixel coordinates (matches your 640x480 window)
	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	gluOrtho2D(0, 640, 0, 480);

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	// Set color BEFORE glRasterPos2f
	glColor3f(r, g, b);
	glRasterPos2f(x, y);

	// Draw the string
	glPushAttrib(GL_LIST_BIT);
	glListBase(fontBase - 32);
	glCallLists((GLsizei)strlen(text), GL_UNSIGNED_BYTE, text);
	glPopAttrib();

	// Restore 3D projection & state
	glPopMatrix();
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);
	glPopAttrib();
}

// Draws a crosshair at the center of the screen. 
// If canInteract is true, it draws a more complex crosshair indicating interaction is possible.
void DrawCrosshair(bool canInteract = false)
{
	GLint viewport[4];
	glGetIntegerv(GL_VIEWPORT, viewport);

	float cx = viewport[2] / 2.0f;
	float cy = viewport[3] / 2.0f;

	glPushAttrib(GL_ENABLE_BIT |
		GL_LINE_BIT |
		GL_CURRENT_BIT |
		GL_DEPTH_BUFFER_BIT);

	// Switch to 2D drawing
	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();

	glOrtho(0, viewport[2], viewport[3], 0, -1, 1);

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glDisable(GL_DEPTH_TEST);
	glDisable(GL_TEXTURE_2D);
	glDisable(GL_LIGHTING);

	// Draw filled circle
	auto DrawFilledCircle = [](float radius)
		{
			glBegin(GL_TRIANGLE_FAN);

			glVertex2f(0, 0);

			for (int i = 0; i <= 64; i++)
			{
				float a = 2.0f * 3.14159265f * i / 64;

				glVertex2f(
					cos(a) * radius,
					sin(a) * radius
				);
			}

			glEnd();
		};

	// Draw circle outline
	auto DrawCircleOutline = [](float radius)
		{
			glBegin(GL_LINE_LOOP);

			for (int i = 0; i < 64; i++)
			{
				float a = 2.0f * 3.14159265f * i / 64;

				glVertex2f(
					cos(a) * radius,
					sin(a) * radius
				);
			}

			glEnd();
		};

	glTranslatef(cx, cy, 0);

	if (canInteract)
	{
		// Black background outline
		glColor3f(0, 0, 0);
		glLineWidth(5.0f);
		DrawCircleOutline(12);

		// White outer circle
		glColor3f(1, 1, 1);
		glLineWidth(2.5f);
		DrawCircleOutline(12);

		// Black border around center
		glColor3f(0, 0, 0);
		DrawFilledCircle(8);

		// White center
		glColor3f(1, 1, 1);
		DrawFilledCircle(5);
	}
	else
	{
		// Black outline
		glColor3f(0, 0, 0);
		glLineWidth(4.0f);
		DrawCircleOutline(9);

		// White filled center
		glColor3f(1, 1, 1);
		DrawFilledCircle(7);
	}

	// Restore OpenGL state
	glPopMatrix();

	glMatrixMode(GL_PROJECTION);
	glPopMatrix();

	glMatrixMode(GL_MODELVIEW);

	glPopAttrib();
}
