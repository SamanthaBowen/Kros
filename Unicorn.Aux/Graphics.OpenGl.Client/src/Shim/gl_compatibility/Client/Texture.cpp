#include <iostream>
#include <GL/gl.h>

#include "Implementation/ProcedureMap.hpp"
#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glClientActiveTexture(GLenum texture)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glClientActiveTexture)>("glClientActiveTexture");
		return original(texture);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glClientActiveTexture);
