#include <iostream>
#include <GL/gl.h>

#include "Implementation/ProcedureMap.hpp"
#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glPushAttrib(GLbitfield mask)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glPushAttrib)>("glPushAttrib");

		cout << "Calling glPushAttrib." << endl;
		return original(mask);
	}

	void glPopAttrib()
	{
		static const auto original = Originals::GetOriginalGl<decltype(glPopAttrib)>("glPopAttrib");

		cout << "Calling glPopAttrib." << endl;
		return original();
	}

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

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glPushAttrib);
DEFINE_PROCEDURE(glPopAttrib);
DEFINE_PROCEDURE(glPushClientAttrib);
DEFINE_PROCEDURE(glPopClientAttrib);
