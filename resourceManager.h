#pragma once
#include "window.h"

enum class Texture
{
	SKYFRONT, SKYBACK, SKYLEFT, SKYRIGHT, SKYTOP, SKYBOTTOM, BRICK, CRATE, TILE,GRASS, NONE
};

static void bindTexture(Texture texture)
{
	using enum Texture;
	glEnable(GL_TEXTURE_2D);
	switch (texture)
	{
	case SKYFRONT:	glBindTexture(GL_TEXTURE_2D, LoadTexture("G1_front.bmp"));	break;
	case SKYBACK:	glBindTexture(GL_TEXTURE_2D, LoadTexture("G1_back.bmp"));	break;
	case SKYLEFT:	glBindTexture(GL_TEXTURE_2D, LoadTexture("G1_left.bmp"));	break;
	case SKYRIGHT:	glBindTexture(GL_TEXTURE_2D, LoadTexture("G1_right.bmp"));	break;
	case SKYTOP:	glBindTexture(GL_TEXTURE_2D, LoadTexture("G1_top.bmp"));	break;
	case SKYBOTTOM: glBindTexture(GL_TEXTURE_2D, LoadTexture("G1_bottom.bmp")); break;
	case BRICK:		glBindTexture(GL_TEXTURE_2D, LoadTexture("brick.bmp"));		break;
	case CRATE:		glBindTexture(GL_TEXTURE_2D, LoadTexture("crate.bmp"));		break;
	case TILE:		glBindTexture(GL_TEXTURE_2D, LoadTexture("tiles.bmp"));		break;
	case GRASS:		glBindTexture(GL_TEXTURE_2D, LoadTexture("grass.bmp"));		break;
	case NONE:		glDisable(GL_TEXTURE_2D); break;
	}
}

// one face of the sky: choose the picture, stop it from repeating, draw a square
static void SkyFace(Texture texture, float x0, float y0, float z0, float x1, float y1, float z1,
    float x2, float y2, float z2, float x3, float y3, float z3)
{
    bindTexture(texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);   // no thin lines at the edges
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex3f(x0, y0, z0);
    glTexCoord2f(1, 0); glVertex3f(x1, y1, z1);
    glTexCoord2f(1, 1); glVertex3f(x2, y2, z2);
    glTexCoord2f(0, 1); glVertex3f(x3, y3, z3);
    glEnd();
}

// a big box around (0, 0, 0); we stand inside it and see its 6 faces
static void DrawSkybox(float s)
{
    using enum Texture;
    float offset = s - 20;
    glTranslated(0, offset, 0);
    SkyFace(SKYFRONT, -s, -s, -s, s, -s, -s, s, s, -s, -s, s, -s);
    SkyFace(SKYBACK, s, -s, s, -s, -s, s, -s, s, s, s, s, s);
    SkyFace(SKYLEFT, -s, -s, s, -s, -s, -s, -s, s, -s, -s, s, s);
    SkyFace(SKYRIGHT, s, -s, -s, s, -s, s, s, s, s, s, s, -s);
    SkyFace(SKYTOP, -s, s, -s, s, s, -s, s, s, s, -s, s, s);
    glTranslated(0, 1.5f, 0);
    SkyFace(SKYBOTTOM, -s, -s, s, s, -s, s, s, -s, -s, -s, -s, -s);
    glTranslated(0, -1.5f, 0);
    glTranslated(0, offset, 0);
}

