#include "OpaqueStub.hpp"

#include <Kros/Core/Symbolic/detail/OpaqueStubImpl.hpp>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueStub::~OpaqueStub()
{
}

OpaqueId OpaqueStub::GetId() const
{
	return mImpl->GetId();
}

const OpaqueClass& OpaqueStub::GetClass() const
{
	return mImpl->GetClass();
}
