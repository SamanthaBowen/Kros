#include "OpaqueConstructorFuncData.hpp"

#include <ios>

#include "Kros/Core/Symbolic/Struct.hpp"
#include "Kros/Core/Symbolic/Standard/Standard.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueConstructorFuncData::OpaqueConstructorFuncData(const Struct& other) :
	Info(object_cast<ConstructorInfo>(other.at(Standard::Constructor::Info::symbol()))),
	Implementation(object_cast<Function>(other.at(Standard::OpaqueConstructorFuncData::Implementation::symbol())))
{
}

OpaqueConstructorFuncData::operator Struct() const
{
	return
		{
			{ (Symbol)Standard::Constructor::Info::symbol(), (Object)Info },
			{ (Symbol)Standard::OpaqueConstructorFuncData::Implementation::symbol(), (Object)Implementation },
		};
}

string OpaqueConstructorFuncData::to_string() const
{
	ostringstream str;

	str << boolalpha;
	str << "opaqueconstructorfuncdata { ";
	str << "Info = " << Info << ", Implementation = " << Implementation;
	str << " }";

	return str.str();
}
