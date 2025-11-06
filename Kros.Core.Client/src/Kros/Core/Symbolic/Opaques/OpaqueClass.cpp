#include "OpaqueClass.hpp"

#include <mutex>
#include <shared_mutex>
#include <unordered_map>

#include <Kros/Utils/Casts.hpp>
#include <Kros/Core/Symbolic/Standard/Standard.hpp>

#include "detail/OpaqueClassImpl.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;


OpaqueClass OpaqueClass::symbolic_type()
{
	static shared_ptr<OpaqueClassImpl> sInstance = OpaqueClassImpl::GenerateOpaqueClassOpaqueClassImpl();

	return sInstance;
}

OpaqueClass OpaqueClass::Create(OpaqueClassInfo info)
{
	// TODO: return make_shared<OpaqueClassImpl>(move(info));
	throw logic_error("Internal Kros Error: Not yet implemented.");
}

OpaqueClass::OpaqueClass(shared_ptr<OpaqueClassImpl> impl) :
	mImpl(move(impl))
{
}

OpaqueClass::OpaqueClass(shared_ptr<Opaque> other) :
	mImpl(checked_dynamic_pointer_cast<OpaqueClassImpl>(move(other)))
{
}

OpaqueClass::OpaqueClass(nullptr_t other) :
	mImpl(other)
{
}

OpaqueClass::~OpaqueClass()
{
}

OpaqueClass::operator shared_ptr<Opaque>() const
{
	return mImpl;
}

OpaqueClassInfo OpaqueClass::GetInfo() const
{
	return mImpl->GetInfo();
}

bool OpaqueClass::SubtypeOf(const ConceptClass& type) const
{
	return mImpl->SubtypeOf(type);
}

bool OpaqueClass::SubtypeOf(const DataClass& type) const
{
	return Standard::Opaque::value().SubtypeOf(type);
}

bool OpaqueClass::SubtypeOf(const OpaqueClass& type) const
{
	return mImpl->SubtypeOf(type.mImpl.get());
}
