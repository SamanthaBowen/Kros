#include "Task.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

Symbol Task::symbol()
{
	return symbols::Task::symbol();
}

OpaqueClass Task::symbolic_type()
{
	static const OpaqueClass gSymbolicType = OpaqueClass::Export<Task>();

	return gSymbolicType;
}

Intent Task::GetIntent() const
{
	return GetIntentImpl();
}
