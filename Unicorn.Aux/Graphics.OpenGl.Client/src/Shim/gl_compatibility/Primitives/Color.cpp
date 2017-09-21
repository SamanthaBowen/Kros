#include <iostream>
#include <GL/gl.h>

#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	// TODO: All glColor* variants.

	void glColor4ub(GLubyte red, GLubyte green, GLubyte blue, GLubyte alpha)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glColor4ub)>("glColor4ub");

		cout << "Calling glColor4ub." << endl;
		return original(red, green, blue, alpha);
	}
}
