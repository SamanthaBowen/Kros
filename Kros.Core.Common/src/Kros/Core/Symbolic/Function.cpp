#include "Function.hpp"

#include "Opaques/OpaqueProc.hpp"
#include "Opaques/OpaqueConstructor.hpp"
#include "detail/ObjectCasters/Functions.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

bool ObjectCaster<Function>::Is(const Object& obj)
{
	return ObjectCaster<Function::FunctionVariant>::Is(obj);
}

Object ObjectCaster<Function>::ToObject(const Function& val)
{
	return ObjectCaster<Function::FunctionVariant>::ToObject(val.mValue);
}

Function ObjectCaster<Function>::FromObject(const Object& obj)
{
	return ObjectCaster<Function::FunctionVariant>::FromObject(obj);
}

Function::Function(FunctionVariant value) :
	mValue(move(value))
{
}

string Function::to_string() const
{
	return visit([](auto&& arg) { return arg.to_string(); }, mValue);
}

Function::operator Object() const
{
	return visit([](auto&& arg) { return (Object)arg; }, mValue);
}

Object Function::Apply(Object arg) const
{
	if (const auto lambda = get_if<Lambda>(&mValue))
		return ThisContext::Evaluate(lambda->Substitute(Literal { move(arg) }));
	else if (const auto intrinsicFunc = get_if<IntrinsicFunc>(&mValue))
		return intrinsicFunc->Apply(move(arg));
	else if (const auto opaqueProcFunc = get_if<OpaqueProcFunc>(&mValue))
		return OpaqueProc { *opaqueProcFunc, arg };
	else if (const auto opaqueConstructorFunc = get_if<OpaqueConstructorFunc>(&mValue))
		return opaqueConstructorFunc->Apply(move(arg));
	else
		throw logic_error("Internal Kros Error: Custom function types not yet supported.");
}
