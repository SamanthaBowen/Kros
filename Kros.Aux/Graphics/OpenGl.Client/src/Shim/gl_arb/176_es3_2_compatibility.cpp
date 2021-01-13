#include <iostream>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"

#include <GL/glcorearb.h>

using namespace std;

extern "C"
{
	// TODO: Implement (this is Tessellation related).

	void glPrimitiveBoundingBoxARB
	(
		GLfloat minX, GLfloat minY, GLfloat minZ, GLfloat minW,
		GLfloat maxX, GLfloat maxY, GLfloat maxZ, GLfloat maxW
	)
	{
		cerr << "glPrimitiveBoundingBoxARB not supported." << endl;
		std::terminate();
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glPrimitiveBoundingBoxARB);
