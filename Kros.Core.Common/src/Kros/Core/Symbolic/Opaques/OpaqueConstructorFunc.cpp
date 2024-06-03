#include "OpaqueConstructorFunc.hpp"

#include <Kros/Core/Symbolic/Opaques/OpaqueAccess.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueConstructorFuncImpl.hpp>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

bool SymbolicTraits<OpaqueConstructorFunc>::Is(ObjectDataView data)
{
	return SymbolicTraits<shared_ptr<OpaqueConstructorFuncImpl>>::Is(data);
}

OpaqueConstructorFunc SymbolicTraits<OpaqueConstructorFunc>::FromData(ObjectDataView data)
{
	return SymbolicTraits<shared_ptr<OpaqueConstructorFuncImpl>>::FromData(data);
}

ObjectData SymbolicTraits<OpaqueConstructorFunc>::ToData(const OpaqueConstructorFunc& obj)
{
	return SymbolicTraits<shared_ptr<Opaque>>::ToData(obj);
}

OpaqueConstructorFunc Serializer<OpaqueConstructorFunc>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return OpaqueConstructorFunc(Serializer<shared_ptr<OpaqueConstructorFuncImpl>>::Read(data, meta));
}

void Serializer<OpaqueConstructorFunc>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const OpaqueConstructorFunc& obj)
{
	Serializer<shared_ptr<OpaqueConstructorFuncImpl>>::Write(data, meta, obj.mImpl);
}

string OpaqueConstructorFunc::to_string() const
{
	return OpaqueAccess(mImpl).to_string();
}

OpaqueConstructor OpaqueConstructorFunc::Apply(Object arg) const
{
	return OpaqueConstructor { *this, std::move(arg) };
}
