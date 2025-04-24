#include "OpaqueProc.hpp"

#include "Kros/Core/Symbolic/detail/Serializers/Object.hpp"
#include "Kros/Core/Symbolic/detail/Serializers/Opaques.hpp"
#include "Kros/Core/Symbolic/Standard/Standard.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

OpaqueConstructor::OpaqueConstructor(const Struct& other) :
	Function(object_cast<OpaqueConstructorFunc>(other.at(Standard::OpaqueConstructor::Function::symbol()))),
	Argument(other.at(Standard::OpaqueConstructor::Argument::symbol()))
{
}

OpaqueConstructor::operator Struct() const
{
	return
		{
			{ (Symbol)Standard::OpaqueConstructor::Function::symbol(), (Object)Function },
			{ (Symbol)Standard::OpaqueConstructor::Argument::symbol(), Argument },
		};
}

FiatDataClass OpaqueConstructor::symbolic_type()
{
	return Standard::OpaqueConstructor::value();
}

string OpaqueConstructor::to_string() const
{
	return Function.to_string() + "(" + Argument.to_literal_string() + ")";
}
