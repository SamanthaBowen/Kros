#include "Service.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

Symbol Service::symbol()
{
	return symbols::Service::symbol();
}

OpaqueClass Service::symbolic_type()
{
	static const OpaqueClass gSymbolicType = OpaqueClass::Export<Service>();

	return gSymbolicType;
}

Service::Service(ServiceIntent intent) :
	Opaque(symbolic_type()),
	mIntent(move(intent))
{
}

ServiceIntent Service::GetIntent() const
{
	return mIntent;
}

Intent Service::GetIntentImpl() const
{
	return mIntent;
}
