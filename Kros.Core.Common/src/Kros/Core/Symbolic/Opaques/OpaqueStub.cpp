#include "OpaqueStub.hpp"

#include <Kros/Core/Symbolic/Opaques/detail/OpaqueStubImpl.hpp>

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueStub::~OpaqueStub()
{
}

string OpaqueStub::to_string() const
{
	// TODO: Use hex.
	return "opaquestub(" + std::to_string(GetId()) + ")";
}

OpaqueId OpaqueStub::GetId() const
{
	return mImpl->GetId();
}

const OpaqueClass& OpaqueStub::GetClass() const
{
	return mImpl->GetClass();
}
