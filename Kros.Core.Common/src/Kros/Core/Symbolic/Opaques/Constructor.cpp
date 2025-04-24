#include "Constructor.hpp"

#include "Kros/Core/Symbolic/detail/ObjectCasters/Opaques.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

bool ObjectCaster<Constructor>::Is(const Object& obj)
{
	return ObjectCaster<Constructor::ConstructorVariant>::Is(obj);
}

Object ObjectCaster<Constructor>::ToObject(const Constructor& val)
{
	return ObjectCaster<Constructor::ConstructorVariant>::ToObject(val.mValue);
}

Constructor ObjectCaster<Constructor>::FromObject(const Object& obj)
{
	return ObjectCaster<Constructor::ConstructorVariant>::FromObject(obj);
}

Constructor::Constructor(ConstructorVariant value) :
	mValue(move(value))
{
}

string Constructor::to_string() const
{
	return visit([](auto&& arg) { return arg.to_string(); }, mValue);
}

Constructor::operator Object() const
{
	return visit([](auto&& arg) { return (Object)arg; }, mValue);
}

ConstructorInfo Constructor::GetInfo() const
{
	return visit([](auto&& arg) { return arg.GetInfo(); }, mValue);
}

OpaqueClass Constructor::GetConstructedClass() const
{
	return visit([](auto&& arg) { return arg.GetConstructedClass(); }, mValue);
}

namespace
{
	struct OpaqueResolver
	{
		OpaqueConstructor operator ()(const OpaqueConstructor& obj) { return obj; };
		OpaqueConstructor operator ()(OpaqueConstructor&& obj) { return move(obj); };
	};
}

OpaqueConstructor Constructor::ResolveToOpaque() const&
{
	return visit(OpaqueResolver(), mValue);
}

OpaqueConstructor Constructor::ResolveToOpaque() &&
{
	return visit(OpaqueResolver(), move(mValue));
}
