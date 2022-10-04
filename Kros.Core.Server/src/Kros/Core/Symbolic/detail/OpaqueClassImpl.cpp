#include "OpaqueClassImpl.hpp"

#include "Kros/Core/Symbolic/OpaqueClass.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

shared_ptr<OpaqueClassImpl> OpaqueClassImpl::GenerateOpaqueClassOpaqueClassImpl()
{
	auto impl = shared_ptr<OpaqueClassImpl>(new OpaqueClassImpl(Opaque::uninitialized_class));

	impl->mClass = impl;
	return impl;
}

OpaqueClassImpl::OpaqueClassImpl(Opaque::uninitialized_class_t class_) :
	Opaque(class_)
{
}

OpaqueClassImpl::OpaqueClassImpl(/* TODO: OpaqueClassInfo */) :
	Opaque(OpaqueClass::symbolic_type())
{
}

bool OpaqueClassImpl::SubtypeOf(const OpaqueClassImpl* type) const
{
	// TODO: Use OpaqueClassInfo
	return this == type;
}
