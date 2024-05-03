#include <Kros/Core/Symbolic/Opaques/OpaqueConcreteConstructor.hpp>

#include "detail/OpaqueManager.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueAccess OpaqueConcreteConstructor::CreateInstance() const
{
	return OpaqueManager::Create(*this);
}

string OpaqueConcreteConstructor::to_string() const
{
	return mFunction.to_string() + "(" + Argument.to_literal_string() + ")";
}
