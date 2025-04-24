#include "ConceptClass.hpp"

#include "Object.hpp"
#include "detail/ObjectCasters/Types.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

bool ObjectCaster<ConceptClass>::Is(const Object& obj)
{
	if (obj.mData.Type.GetPrimitiveType() == ObjectPrimitiveType::FiatConceptClass)
		return true;
	else
		return false;
}

Object ObjectCaster<ConceptClass>::ToObject(const ConceptClass& obj)
{
	return Object(obj);
}

ConceptClass ObjectCaster<ConceptClass>::FromObject(const Object& obj)
{
	return ConceptClass::MakeImplVariant(obj);
}

ConceptClass::ImplVariant ConceptClass::MakeImplVariant(const Object& obj)
{
	if (obj.mData.Type.GetPrimitiveType() == ObjectPrimitiveType::FiatConceptClass)
		return object_cast<FiatConceptClass>(obj);
	else
		throw bad_cast();
}

string ConceptClass::to_string() const
{
	return visit([](auto&& arg) { return arg.to_string(); }, mValue);
}

ConceptClass::operator Object() const
{
	return visit([](auto&& arg) { return (Object)arg; }, mValue);
}

int ConceptClass::arbitrary_compare(const ConceptClass& rhs) const
{
	return Object(*this).arbitrary_compare(rhs);
}

bool ConceptClass::SubtypeOf(const ConceptClass& type) const
{
	if (*this == type)
		return true;
	else
	{
		const auto& directBases = GetInfo().DirectBases;

		for (const auto& directBase : directBases)
		{
			if (directBase.SubtypeOf(type))
				return true;
		}
	}

	return false;
}

const ConceptClassInfo& ConceptClass::GetInfo() const
{
	return visit([](auto&& arg) { return arg.GetInfo(); }, mValue);
}
