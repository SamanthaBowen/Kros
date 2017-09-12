#include <iostream>
#include <type_traits>

#include "Implementation/ProcedureMap.hpp"

#define GLX_GLXEXT_PROTOTYPES
#include <GL/glx.h>
#include <GL/glxext.h>

#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	GLXContext glXCreateContextAttribsARB(Display *dpy, GLXFBConfig config, GLXContext share_context, Bool direct, const int *attrib_list)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXCreateContextAttribsARB)>("glXCreateContextAttribsARB");

		cout << "Called glXCreateContextAttribsARB." << endl;
		return original(dpy, config, share_context, direct, attrib_list);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

//DEFINE_PROCEDURE(glXCreateContextAttribsARB);
