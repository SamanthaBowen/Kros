#include <iostream>
#include <GL/gl.h>

#include "Implementation/ProcedureMap.hpp"
#include "Originals/Libraries.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glEnableClientState(GLenum cap)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glEnableClientState)>("glEnableClientState");
		return original(cap);
	}

	void glDisableClientState(GLenum cap)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glDisableClientState)>("glDisableClientState");
		return original(cap);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glEnableClientState);
DEFINE_PROCEDURE(glDisableClientState);
