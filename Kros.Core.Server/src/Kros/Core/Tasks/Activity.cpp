#include "Activity.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

Symbol Activity::symbol()
{
	return symbols::Activity::symbol();
}

OpaqueClass Activity::symbolic_type()
{
	static const OpaqueClass gSymbolicType = OpaqueClass::Export<Activity>();

	return gSymbolicType;
}

Activity::Activity(ActivityIntent intent) :
	Opaque(symbolic_type()),
	mIntent(move(intent))
{
}

Intent Activity::GetIntentImpl() const
{
	return mIntent;
}
