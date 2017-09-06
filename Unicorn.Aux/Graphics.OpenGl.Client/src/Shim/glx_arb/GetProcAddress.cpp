#include <iostream>
#include <type_traits>
#include <GL/glx.h>

#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	add_pointer_t<void()> glXGetProcAddressARB(const GLubyte *procName)
	{
		/**/
		static const auto original = Originals::GetOriginalGlx<decltype(glXGetProcAddressARB)>("glXGetProcAddressARB");
		return original(procName);
		/**/
		//return glXGetProcAddress(procName);
	}
}
