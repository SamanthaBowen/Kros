#include <iostream>
#include <GL/gl.h>

#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glClientActiveTexture(GLenum texture)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glClientActiveTexture)>("glClientActiveTexture");

		cout << "Calling glClientActiveTexture." << endl;
		return original(texture);
	}
}
