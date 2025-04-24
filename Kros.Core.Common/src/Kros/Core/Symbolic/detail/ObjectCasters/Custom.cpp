#include "Custom.hpp"

#include "Kros/Core/Symbolic/Object.hpp"

using namespace std;
using namespace Kros::Core;

OpaqueAccess detail::ObjectCastToOpaqueAccess(const Object& obj)
{
	return object_cast<OpaqueAccess>(obj);
}
