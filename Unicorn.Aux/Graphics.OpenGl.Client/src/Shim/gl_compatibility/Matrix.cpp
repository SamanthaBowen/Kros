#include <iostream>

#include <GL/gl.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Implementation/Context.hpp"

using namespace std;
using namespace glm;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glMatrixMode(GLenum mode)
	{
		Context::CurrentContext->GetCompatabilityLayer()->SetCurrentMatrixMode(mode);
	}

	void glPushMatrix()
	{
		Context::CurrentContext->GetCompatabilityLayer()->PushCurrentMatrix();
	}

	void glPopMatrix()
	{
		Context::CurrentContext->GetCompatabilityLayer()->PopCurrentMatrix();
	}

	void glLoadMatrixd(const GLdouble *m)
	{
		dmat4 matrix(m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7], m[8], m[9], m[10], m[11], m[12], m[13], m[14], m[15]);

		Context::CurrentContext->GetCompatabilityLayer()->SetCurrentMatrix(matrix);
	}

	void glLoadMatrixf(const GLfloat *m)
	{
		mat4 matrix(m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7], m[8], m[9], m[10], m[11], m[12], m[13], m[14], m[15]);

		Context::CurrentContext->GetCompatabilityLayer()->SetCurrentMatrix(matrix);
	}

	void glLoadIdentity()
	{
		Context::CurrentContext->GetCompatabilityLayer()->SetCurrentMatrix(dmat4());
	}

	void glMultMatrixd(const GLdouble *m)
	{
		dmat4 current = Context::CurrentContext->GetCompatabilityLayer()->GetCurrentMatrix();
		dmat4 matrix(m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7], m[8], m[9], m[10], m[11], m[12], m[13], m[14], m[15]);

		Context::CurrentContext->GetCompatabilityLayer()->SetCurrentMatrix(current * matrix);
	}

	void glMultMatrixf(const GLfloat *m)
	{
		dmat4 current = Context::CurrentContext->GetCompatabilityLayer()->GetCurrentMatrix();
		dmat4 matrix(m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7], m[8], m[9], m[10], m[11], m[12], m[13], m[14], m[15]);

		Context::CurrentContext->GetCompatabilityLayer()->SetCurrentMatrix(current * matrix);
	}

	void glFrustum(GLdouble left, GLdouble right, GLdouble bottom, GLdouble top, GLdouble nearVal, GLdouble farVal)
	{
		dmat4 current = Context::CurrentContext->GetCompatabilityLayer()->GetCurrentMatrix();
		dmat4 fm = glm::frustum(left, right, bottom, top, nearVal, farVal);

		Context::CurrentContext->GetCompatabilityLayer()->SetCurrentMatrix(current * fm);
	}

	void glOrtho(GLdouble left, GLdouble right, GLdouble bottom, GLdouble top, GLdouble nearVal, GLdouble farVal)
	{
		dmat4 current = Context::CurrentContext->GetCompatabilityLayer()->GetCurrentMatrix();
		dmat4 om = glm::ortho(left, right, bottom, top, nearVal, farVal);

		Context::CurrentContext->GetCompatabilityLayer()->SetCurrentMatrix(current * om);
	}

	void glTranslated(GLdouble x, GLdouble y, GLdouble z)
	{
		dmat4 current = Context::CurrentContext->GetCompatabilityLayer()->GetCurrentMatrix();

		Context::CurrentContext->GetCompatabilityLayer()->SetCurrentMatrix(glm::translate(current, dvec3(x, y , z)));
	}

	void glTranslatef(GLfloat x, GLfloat y, GLfloat z)
	{
		dmat4 current = Context::CurrentContext->GetCompatabilityLayer()->GetCurrentMatrix();

		Context::CurrentContext->GetCompatabilityLayer()->SetCurrentMatrix(glm::translate(current, dvec3(x, y , z)));
	}

	void glRotated(GLdouble angle, GLdouble x, GLdouble y, GLdouble z)
	{
		dmat4 current = Context::CurrentContext->GetCompatabilityLayer()->GetCurrentMatrix();
		Context::CurrentContext->GetCompatabilityLayer()->SetCurrentMatrix(glm::rotate(current, radians(angle), dvec3(x, y , z)));
	}

	void glRotatef(GLfloat angle, GLfloat x, GLfloat y, GLfloat z)
	{
		dmat4 current = Context::CurrentContext->GetCompatabilityLayer()->GetCurrentMatrix();
		Context::CurrentContext->GetCompatabilityLayer()->SetCurrentMatrix(glm::rotate(current, double(radians(angle)), dvec3(x, y , z)));
	}

	void glScaled(GLdouble x, GLdouble y, GLdouble z)
	{
		dmat4 current = Context::CurrentContext->GetCompatabilityLayer()->GetCurrentMatrix();
		Context::CurrentContext->GetCompatabilityLayer()->SetCurrentMatrix(glm::scale(current, dvec3(x, y, z)));
	}

	void glScalef(GLfloat x, GLfloat y, GLfloat z)
	{
		dmat4 current = Context::CurrentContext->GetCompatabilityLayer()->GetCurrentMatrix();
		Context::CurrentContext->GetCompatabilityLayer()->SetCurrentMatrix(glm::scale(current, dvec3(x, y, z)));
	}
}
