#include <iostream>
#include <GL/gl.h>

#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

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
