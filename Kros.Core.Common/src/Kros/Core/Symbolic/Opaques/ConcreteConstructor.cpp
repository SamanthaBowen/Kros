#include "ConcreteConstructor.hpp"

#include "OpaqueConcreteConstructor.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

ConcreteConstructor SymbolicTraits<ConcreteConstructor>::FromData(ObjectDataView data)
{
	return ConcreteConstructor(SymbolicTraits<Constructor>::FromData(data));
}

ObjectData SymbolicTraits<ConcreteConstructor>::ToData(const ConcreteConstructor& obj)
{
	return SymbolicTraits<Constructor>::ToData(obj);
}

ConcreteConstructor::operator Constructor() const
{
	return mValue;
}

OpaqueAccess ConcreteConstructor::CreateInstance() const
{
	return OpaqueConcreteConstructor(mValue.ResolveToOpaque()).CreateInstance();
}
