#include <Kros/Core/Symbolic/Opaques/OpaqueProcFunc.hpp>

#include <Kros/Core/Symbolic/Standard/Standard.hpp>
#include <Kros/Core/Symbolic/detail/Serializers/Opaques.hpp>

#include "detail/OpaqueProcFuncImpl.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueProcFunc Serializer<OpaqueProcFunc>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return OpaqueProcFunc(Serializer<shared_ptr<OpaqueProcFuncImpl>>::Read(data, meta));
}

void Serializer<OpaqueProcFunc>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const OpaqueProcFunc& obj)
{
	Serializer<shared_ptr<OpaqueProcFuncImpl>>::Write(data, meta, obj.mImpl);
}

OpaqueClass OpaqueProcFunc::symbolic_type()
{
	static OpaqueClass sInstance = Standard::OpaqueProcFunc::value();

	return sInstance;
}

OpaqueProcFunc::OpaqueProcFunc(Object other) :
	mImpl((shared_ptr<detail::OpaqueProcFuncImpl>)other)
{
}

OpaqueProcFunc::OpaqueProcFunc(shared_ptr<detail::OpaqueProcFuncImpl> impl) :
	mImpl(move(impl))
{
}

OpaqueProcFunc::OpaqueProcFunc(function<Object(const Object&)> implementation) :
	mImpl(nullptr)
{
	throw logic_error("Internal Kros Error: Not Yet Implemented");
}

OpaqueProcFunc::~OpaqueProcFunc()
{
}

OpaqueProcFunc::operator shared_ptr<Opaque>() const
{
	return mImpl;
}

OpaqueProcFunc::operator Object() const
{
	return mImpl;
}

Object OpaqueProcFunc::ApplyAndInvoke(const Object& argument) const
{
	return mImpl->ApplyAndInvoke(argument);
}
