#include "Kros/Core/Symbolic/OpaqueClassInfo.hpp"

#include "Kros/Core/Symbolic/Struct.hpp"
#include "Kros/Core/Symbolic/Standard/Standard.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueClassInfo::OpaqueClassInfo(const Struct& other) :
	DirectBases((set<OpaqueClass>)other.at(Standard::OpaqueClassInfo::DirectBases::symbol()))
{
}

OpaqueClassInfo::OpaqueClassInfo(set<OpaqueClass> directBases) :
	DirectBases(move(directBases))
{
}

OpaqueClassInfo::operator Struct() const
{
	return
		{
			{ (Symbol)Standard::OpaqueClassInfo::DirectBases::symbol(), (Object)DirectBases }
		};
}

string OpaqueClassInfo::to_string() const
{
	ostringstream str;

	str << "opaqueclassinfo { ";
	str << "DirectBases = { ";

	bool first = true;

	for (const auto& directBase : DirectBases)
	{
		if (first)
			first = false;
		else
			str << ", ";

		str << ((Object)directBase).to_literal_string() << " ";
	}

	str << "} }";
	return str.str();
}
