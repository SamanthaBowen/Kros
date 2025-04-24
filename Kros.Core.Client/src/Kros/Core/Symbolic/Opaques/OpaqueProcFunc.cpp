#include <Kros/Core/Symbolic/Opaques/OpaqueProcFunc.hpp>

#include <Kros/Core/Symbolic/Standard/Standard.hpp>

#include "detail/OpaqueProcFuncImpl.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueClass OpaqueProcFunc::symbolic_type()
{
	static OpaqueClass sInstance = Standard::OpaqueProcFunc::value();

	return sInstance;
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

Object OpaqueProcFunc::ApplyAndInvoke(const Object& argument) const
{
	return mImpl->ApplyAndInvoke(argument);
}
