#include <iostream>
#include <GL/gl.h>

#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glPushClientAttrib(GLbitfield mask)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glPushClientAttrib)>("glPushClientAttrib");

		cout << "Calling glPushClientAttrib." << endl;
		return original(mask);
	}

	void glPopClientAttrib()
	{
		static const auto original = Originals::GetOriginalGl<decltype(glPopClientAttrib)>("glPopClientAttrib");

		cout << "Calling glPopClientAttrib." << endl;
		return original();
	}
}
