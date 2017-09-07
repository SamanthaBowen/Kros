#include <iostream>
#include <type_traits>
#include <GL/glx.h>

#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	Display *glXGetCurrentDisplay()
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXGetCurrentDisplay)>("glXGetCurrentDisplay");
		return original();
	}
}
