/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include <GL/gl.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"

using namespace std;
using namespace glm;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

static inline CompatibilityLayer *GetCompatibilityLayer()
{
	return Context::GetCurrent()->GetCompatibilityLayer();
}

extern "C"
{
	void glMatrixMode(GLenum mode)
	{
		GetCompatibilityLayer()->SetCurrentMatrixMode(mode);
	}

	void glPushMatrix()
	{
		GetCompatibilityLayer()->PushCurrentMatrix();
	}

	void glPopMatrix()
	{
		GetCompatibilityLayer()->PopCurrentMatrix();
	}

	void glLoadMatrixd(const GLdouble *m)
	{
		dmat4 matrix(m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7], m[8], m[9], m[10], m[11], m[12], m[13], m[14], m[15]);

		GetCompatibilityLayer()->SetCurrentMatrix(matrix);
	}

	void glLoadMatrixf(const GLfloat *m)
	{
		mat4 matrix(m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7], m[8], m[9], m[10], m[11], m[12], m[13], m[14], m[15]);

		GetCompatibilityLayer()->SetCurrentMatrix(matrix);
	}

	void glLoadTransposeMatrixd(const GLdouble *m)
	{
		dmat4 matrix(m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7], m[8], m[9], m[10], m[11], m[12], m[13], m[14], m[15]);

		GetCompatibilityLayer()->SetCurrentMatrix(glm::transpose(matrix));
	}

	void glLoadTransposeMatrixf(const GLfloat *m)
	{
		mat4 matrix(m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7], m[8], m[9], m[10], m[11], m[12], m[13], m[14], m[15]);

		GetCompatibilityLayer()->SetCurrentMatrix(glm::transpose(matrix));
	}

	void glLoadIdentity()
	{
		GetCompatibilityLayer()->SetCurrentMatrix(dmat4());
	}

	void glMultMatrixd(const GLdouble *m)
	{
		dmat4 current = GetCompatibilityLayer()->GetCurrentMatrix();
		dmat4 matrix(m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7], m[8], m[9], m[10], m[11], m[12], m[13], m[14], m[15]);

		GetCompatibilityLayer()->SetCurrentMatrix(current * matrix);
	}

	void glMultMatrixf(const GLfloat *m)
	{
		dmat4 current = GetCompatibilityLayer()->GetCurrentMatrix();
		dmat4 matrix(m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7], m[8], m[9], m[10], m[11], m[12], m[13], m[14], m[15]);

		GetCompatibilityLayer()->SetCurrentMatrix(current * matrix);
	}

	void glMultTransposeMatrixd(const GLdouble *m)
	{
		dmat4 current = GetCompatibilityLayer()->GetCurrentMatrix();
		dmat4 matrix(m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7], m[8], m[9], m[10], m[11], m[12], m[13], m[14], m[15]);

		GetCompatibilityLayer()->SetCurrentMatrix(current * glm::transpose(matrix));
	}

	void glMultTransposeMatrixf(const GLfloat *m)
	{
		dmat4 current = GetCompatibilityLayer()->GetCurrentMatrix();
		dmat4 matrix(m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7], m[8], m[9], m[10], m[11], m[12], m[13], m[14], m[15]);

		GetCompatibilityLayer()->SetCurrentMatrix(current * glm::transpose(matrix));
	}

	void glFrustum(GLdouble left, GLdouble right, GLdouble bottom, GLdouble top, GLdouble nearVal, GLdouble farVal)
	{
		dmat4 current = GetCompatibilityLayer()->GetCurrentMatrix();
		dmat4 fm = glm::frustum(left, right, bottom, top, nearVal, farVal);

		GetCompatibilityLayer()->SetCurrentMatrix(current * fm);
	}

	void glOrtho(GLdouble left, GLdouble right, GLdouble bottom, GLdouble top, GLdouble nearVal, GLdouble farVal)
	{
		dmat4 current = GetCompatibilityLayer()->GetCurrentMatrix();
		dmat4 om = glm::ortho(left, right, bottom, top, nearVal, farVal);

		GetCompatibilityLayer()->SetCurrentMatrix(current * om);
	}

	void glTranslated(GLdouble x, GLdouble y, GLdouble z)
	{
		dmat4 current = GetCompatibilityLayer()->GetCurrentMatrix();

		GetCompatibilityLayer()->SetCurrentMatrix(glm::translate(current, dvec3(x, y , z)));
	}

	void glTranslatef(GLfloat x, GLfloat y, GLfloat z)
	{
		dmat4 current = GetCompatibilityLayer()->GetCurrentMatrix();

		GetCompatibilityLayer()->SetCurrentMatrix(glm::translate(current, dvec3(x, y , z)));
	}

	void glRotated(GLdouble angle, GLdouble x, GLdouble y, GLdouble z)
	{
		dmat4 current = GetCompatibilityLayer()->GetCurrentMatrix();

		GetCompatibilityLayer()->SetCurrentMatrix(glm::rotate(current, radians(angle), dvec3(x, y , z)));
	}

	void glRotatef(GLfloat angle, GLfloat x, GLfloat y, GLfloat z)
	{
		dmat4 current = GetCompatibilityLayer()->GetCurrentMatrix();

		GetCompatibilityLayer()->SetCurrentMatrix(glm::rotate(current, double(radians(angle)), dvec3(x, y , z)));
	}

	void glScaled(GLdouble x, GLdouble y, GLdouble z)
	{
		dmat4 current = GetCompatibilityLayer()->GetCurrentMatrix();

		GetCompatibilityLayer()->SetCurrentMatrix(glm::scale(current, dvec3(x, y, z)));
	}

	void glScalef(GLfloat x, GLfloat y, GLfloat z)
	{
		dmat4 current = GetCompatibilityLayer()->GetCurrentMatrix();

		GetCompatibilityLayer()->SetCurrentMatrix(glm::scale(current, dvec3(x, y, z)));
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glMatrixMode);
DEFINE_PROCEDURE(glPushMatrix);
DEFINE_PROCEDURE(glPopMatrix);
DEFINE_PROCEDURE(glLoadMatrixd);
DEFINE_PROCEDURE(glLoadMatrixf);
DEFINE_PROCEDURE(glLoadTransposeMatrixd);
DEFINE_PROCEDURE(glLoadTransposeMatrixf);
DEFINE_PROCEDURE(glLoadIdentity);
DEFINE_PROCEDURE(glMultMatrixd);
DEFINE_PROCEDURE(glMultMatrixf);
DEFINE_PROCEDURE(glMultTransposeMatrixd);
DEFINE_PROCEDURE(glMultTransposeMatrixf);
DEFINE_PROCEDURE(glFrustum);
DEFINE_PROCEDURE(glOrtho);
DEFINE_PROCEDURE(glTranslated);
DEFINE_PROCEDURE(glTranslatef);
DEFINE_PROCEDURE(glRotated);
DEFINE_PROCEDURE(glRotatef);
DEFINE_PROCEDURE(glScaled);
DEFINE_PROCEDURE(glScalef);
