#include "ConcreteConstructor.hpp"

#include "Kros/Core/Symbolic/detail/ObjectCasters/Opaques.hpp"

#include "OpaqueConcreteConstructor.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

bool ObjectCaster<ConcreteConstructor>::Is(const Object& obj)
{
	return obj.Is<Constructor>() and object_cast<Constructor>(obj).GetInfo().IsConcrete;
}

Object ObjectCaster<ConcreteConstructor>::ToObject(const ConcreteConstructor& obj)
{
	return Object(Constructor(obj));
}

ConcreteConstructor ObjectCaster<ConcreteConstructor>::FromObject(const Object& obj)
{
	return ConcreteConstructor(object_cast<Constructor>(obj));
}

ConcreteConstructor::operator Constructor() const
{
	return mValue;
}

OpaqueAccess ConcreteConstructor::CreateInstance() const
{
	return OpaqueConcreteConstructor(mValue.ResolveToOpaque()).CreateInstance();
}
