#include "OpaqueClassInit.hpp"

#include "Kros/Core/Symbolic/Nullable.hpp"
#include "Kros/Core/Symbolic/Struct.hpp"
#include "Kros/Core/Symbolic/Standard/Opaques.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

FiatDataClass OpaqueClassInit::symbolic_type()
{
	return Standard::OpaqueClassInit::value();
}

OpaqueClassInit::OpaqueClassInit(const Struct& other) :
	Initializer(object_cast<Function>(other.at(Standard::OpaqueClassInit::Initializer::symbol()))),
	StandardConstructorFunction(object_cast<Nullable<Function>>(other.at(Standard::OpaqueClassInit::StandardConstructorFunction::symbol()))),
	Destructor(object_cast<Function>(other.at(Standard::OpaqueClassInit::Destructor::symbol())))
{
}

OpaqueClassInit::OpaqueClassInit
(
	Function initializer,
	optional<Function> standardConstructorFunction,
	Function destructor
) :
	Initializer(move(initializer)),
	StandardConstructorFunction(move(standardConstructorFunction)),
	Destructor(move(destructor))
{
}

OpaqueClassInit::operator Struct() const
{
	return
		{
			{ (Symbol)Standard::OpaqueClassInit::Initializer::symbol(), Initializer },
			{ (Symbol)Standard::OpaqueClassInit::StandardConstructorFunction::symbol(), (Nullable<Function>)StandardConstructorFunction },
			{ (Symbol)Standard::OpaqueClassInit::Destructor::symbol(), Destructor }
		};
}

string OpaqueClassInit::to_string() const
{
	ostringstream str;

	str << "opaqueclassinit { ";
	str << "Initializer = " << Initializer.to_string() << ", ";

	// TODO: Optimize
	if (StandardConstructorFunction.is_notnull())
		str << "StandardConstructorFunction = " << StandardConstructorFunction.value().to_string() << ", ";
	else
		str << "StandardConstructorFunction = " << Object(nullptr).to_literal_string() << ", ";

	str << "Destructor = " << Destructor.to_string();
	str << " }";

	return str.str();
}
