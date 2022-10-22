#include "OpaqueClassImpl.hpp"

#include "Kros/Core/Symbolic/OpaqueClass.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

shared_ptr<OpaqueClassImpl> OpaqueClassImpl::GenerateOpaqueClassOpaqueClassImpl()
{
	const auto info = OpaqueClassInfo(set<OpaqueClass> {});
	auto impl = shared_ptr<OpaqueClassImpl>(new OpaqueClassImpl(Opaque::uninitialized_class, move(info)));

	impl->mClass = impl;
	return impl;
}

OpaqueClassImpl::OpaqueClassImpl(Opaque::uninitialized_class_t class_, OpaqueClassInfo info) :
	Opaque(class_),
	mInfo(move(info))
{
}

OpaqueClassImpl::OpaqueClassImpl(OpaqueClassInfo info) :
	Opaque(OpaqueClass::symbolic_type()),
	mInfo(move(info))
{
}

OpaqueClassInfo OpaqueClassImpl::GetInfo() const
{
	return mInfo;
}

bool OpaqueClassImpl::SubtypeOf(const OpaqueClassImpl* type) const
{
	if (this == type)
		return true;
	else
	{
		for (const auto& directBase : mInfo.DirectBases)
		{
			if (directBase.mImpl->SubtypeOf(type))
				return true;
		}

		return false;
	}
}
