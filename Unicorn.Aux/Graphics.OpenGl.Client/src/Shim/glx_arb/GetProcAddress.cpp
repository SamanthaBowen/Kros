#include <iostream>
#include <type_traits>

#define GLX_GLXEXT_PROTOTYPES
#include <GL/glx.h>
#include <GL/glxext.h>

#include "Implementation/ProcedureMap.hpp"
#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	add_pointer_t<void()> glXGetProcAddressARB(const GLubyte *procName)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXGetProcAddressARB)>("glXGetProcAddressARB");

		// TODO: glXSwapIntervalSGI

		if (auto procedure = ProcedureMap::GetInstance().Get<void()>(string(reinterpret_cast<const char *>(procName))))
			return procedure;
		//else if (string((const char *)procName) == string("glXSwapIntervalSGI"))
		//	return glXGetProcAddressARB((const GLubyte *)"glXSwapIntervalEXT");
		else if (string((const char *)procName) == string("glXCreateContextAttribsARB"))
			return original(procName);
		else
		{
			// TODO: Reenable fallback, since this failure is just for testing.

			cout << "Shim Lookup for \"" << procName << "\" failed." << endl;
			std::terminate();

			//cout << "Shim Lookup for \"" << procName << "\" failed, falling back to original glXGetProcAddressARB." << endl;
			//return original(procName);
		}
	}
}
