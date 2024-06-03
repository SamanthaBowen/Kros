#include "ConstructorInfo.hpp"

#include <ios>

#include "Kros/Core/Symbolic/Struct.hpp"
#include "Kros/Core/Symbolic/Standard/Opaques.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

FiatDataClass ConstructorInfo::symbolic_type()
{
	return Standard::OpaqueClassInit::value();
}

ConstructorInfo::ConstructorInfo(const Struct& other) :
	IsBase(object_cast<bool>(other.at(Standard::ConstructorInfo::IsBase::symbol()))),
	IsConcrete(object_cast<bool>(other.at(Standard::ConstructorInfo::IsConcrete::symbol())))
{
}

ConstructorInfo::operator Struct() const
{
	return
		{
			{ (Symbol)Standard::ConstructorInfo::IsBase::symbol(), (Object)IsBase },
			{ (Symbol)Standard::ConstructorInfo::IsConcrete::symbol(), (Object)IsConcrete },
		};
}

string ConstructorInfo::to_string() const
{
	ostringstream str;

	str << boolalpha;
	str << "constructorinfo { ";
	str << "IsBase = " << IsBase << ", IsConcrete = " << IsConcrete;
	str << " }";

	return str.str();
}
