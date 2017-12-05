#include <GL/gl.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Implementation/Context.hpp"

using namespace std;
using namespace glm;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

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
