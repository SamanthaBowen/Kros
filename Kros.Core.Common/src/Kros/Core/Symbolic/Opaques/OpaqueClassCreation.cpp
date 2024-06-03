#include "OpaqueClassCreation.hpp"

#include "Kros/Core/Symbolic/Standard/Opaques.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

FiatDataClass OpaqueClassCreation::symbolic_type()
{
	return Standard::OpaqueClassCreation::value();
}

OpaqueClassCreation::OpaqueClassCreation(const Struct& other) :
	Info(object_cast<OpaqueClassInfo>(other.at(Standard::OpaqueClass::Info::symbol()))),
	ClassInitializer(object_cast<Function>(other.at(Standard::OpaqueClassCreation::ClassInitializer::symbol())))
{
}

OpaqueClassCreation::OpaqueClassCreation
(
	OpaqueClassInfo info,
	Function classInitializer
) :
	Info(move(info)),
	ClassInitializer(move(classInitializer))
{
}

OpaqueClassCreation::operator Struct() const
{
	return
		{
			{ (Symbol)Standard::OpaqueClass::Info::symbol(), Info },
			{ (Symbol)Standard::OpaqueClassCreation::ClassInitializer::symbol(), ClassInitializer }
		};
}

string OpaqueClassCreation::to_string() const
{
	ostringstream str;

	str << "opaqueclasscreation { ";
	str << "info = " << Info << ", ";
	str << "ClassInitializer = " << ClassInitializer;
	str << " }";

	return str.str();
}
