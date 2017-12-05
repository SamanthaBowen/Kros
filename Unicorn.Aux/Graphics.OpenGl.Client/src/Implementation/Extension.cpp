#include "Extension.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;

Extension::Extension(Extension &&rhs) :
	Name(move(rhs.Name))
{
}

Extension::Extension(string &&name) :
	Name(move(name))
{
}
