#include "ConcreteConstructor.hpp"

#include "OpaqueConcreteConstructor.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;

OpaqueAccess ConcreteConstructor::CreateInstance() const
{
	return OpaqueConcreteConstructor(mValue.ResolveToOpaque()).CreateInstance();
}
