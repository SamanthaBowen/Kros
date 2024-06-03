#include "Constructor.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

Constructor SymbolicTraits<Constructor>::FromData(ObjectDataView data)
{
	// TODO: Optimize
	return Constructor(SymbolicTraits<Object>::FromData(data));
}

ObjectData SymbolicTraits<Constructor>::ToData(const Constructor& obj)
{
	return SymbolicTraits<Object>::ToData(obj);
}

Constructor::ConstructorVariant Constructor::MakeVariant(Object obj)
{
	if (obj.mData.Type.GetPrimitiveType() == ObjectPrimitiveType::OpaqueConstructor)
		return object_cast<OpaqueConstructor>(obj);
	else
	{
		cerr << "Class " << obj.GetDataClass().to_string() << " is not a constructor?" << endl;
		throw bad_cast();
	}
}

Constructor::Constructor(ConstructorVariant value) :
	mValue(move(value))
{
}

Constructor::Constructor(Object other) :
	mValue(MakeVariant(move(other)))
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
