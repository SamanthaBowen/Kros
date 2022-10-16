#include "Kros/Core/Symbolic/OpaqueClassInfo.hpp"

#include "Kros/Core/Symbolic/Struct.hpp"
#include "Kros/Core/Symbolic/Standard/Standard.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueClassInfo::OpaqueClassInfo(const Struct& other) :
	DirectBases(other.at(Standard::OpaqueClassInfo::DirectBases::symbol()))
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
