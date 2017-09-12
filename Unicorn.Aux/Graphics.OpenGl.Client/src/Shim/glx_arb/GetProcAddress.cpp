#include <iostream>
#include <type_traits>
#include <GL/glx.h>

#include "Implementation/ProcedureMap.hpp"
#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	add_pointer_t<void()> glXGetProcAddressARB(const GLubyte *procName)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXGetProcAddressARB)>("glXGetProcAddressARB");

		if (auto procedure = ProcedureMap::GetInstance().Get<void()>(string(reinterpret_cast<const char *>(procName))))
			return procedure;
		else
		{
			cout << "Shim Lookup for \"" << procName << "\" failed, falling back to original glXGetProcAddressARB." << endl;
			return original(procName);
		}
	}
}
