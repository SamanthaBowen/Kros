#include "Extension.hpp"

#include <string_view>

using namespace std;
using namespace Unicorn::Aux::Graphics;
using namespace Unicorn::Aux::Graphics::OpenGl;

Extension::Extension(Extension &&obj) :
	mName(move(obj.mName))
{
}

Extension::Extension(ExtensionName name) :
	mName(name)
{
}
