#include <Kros/Core/Symbolic/Opaques/OpaqueConcreteConstructor.hpp>

#include "detail/OpaqueManager.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

bool ObjectCaster<OpaqueConcreteConstructor>::Is(const Object& obj)
{
	return obj.Is<OpaqueConstructor>() and object_cast<OpaqueConstructor>(obj).GetInfo().IsConcrete;
}

Object ObjectCaster<OpaqueConcreteConstructor>::ToObject(const OpaqueConcreteConstructor& obj)
{
	return OpaqueConstructor(obj);
}

OpaqueConcreteConstructor ObjectCaster<OpaqueConcreteConstructor>::FromObject(const Object& obj)
{
	return OpaqueConcreteConstructor(object_cast<OpaqueConstructor>(obj));
}

OpaqueAccess OpaqueConcreteConstructor::CreateInstance() const
{
	return OpaqueManager::Create(*this);
}

string OpaqueConcreteConstructor::to_string() const
{
	return mFunction.to_string() + "(" + Argument.to_literal_string() + ")";
}
