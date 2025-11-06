#include "Class.hpp"

#include "Object.hpp"
#include "detail/ObjectCasters/Types.hpp"
#include "detail/ObjectCasters/Opaques.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

bool ObjectCaster<Class>::Is(const Object& obj)
{
	return ObjectCaster<Class::ValueVariant>::Is(obj);
}

Object ObjectCaster<Class>::ToObject(const Class& val)
{
	return visit([](auto&& arg) { return (Object)arg; }, val.mValue);
}

Class ObjectCaster<Class>::FromObject(const Object& obj)
{
	return Class::MakeValueVariant(obj);
}

Class::ValueVariant Class::MakeValueVariant(const Object& obj)
{
	if (obj.Is<ConceptClass>())
		return object_cast<ConceptClass>(obj);
	else if (obj.Is<DataClass>())
		return object_cast<DataClass>(obj);
	else if (obj.Is<OpaqueClass>())
		return object_cast<OpaqueClass>(obj);
	else
		throw bad_cast();
}
