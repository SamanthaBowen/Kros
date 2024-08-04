#include "symbols.hpp"

#include "Kros/Core/interface.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

Symbol symbols::Context::symbol()				{ return Subsymbol { Core::interface(), "Context" }; }
Symbol symbols::Context::AppInstance::symbol()	{ return Subsymbol { Context::symbol(), "AppInstance" }; }
Symbol symbols::Context::Domain::symbol()		{ return Subsymbol { Context::symbol(), "Domain" }; }
Symbol symbols::Domain::symbol()				{ return Subsymbol { Core::interface(), "Domain" }; }

Symbol symbols::AppInstance::symbol()			{ return Subsymbol { Core::interface(), "AppInstance" }; }
Symbol symbols::AppInstance::Domain::symbol()	{ return Subsymbol { AppInstance::symbol(), "Domain" }; }

Symbol symbols::Runtime::symbol()			{ return Subsymbol { Core::interface(), "Runtime" }; }
Symbol symbols::Runtime::AppInstance::symbol()	{ return Subsymbol { Runtime::symbol(), "AppInstance" }; }
