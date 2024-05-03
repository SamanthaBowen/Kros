#include "Function.hpp"

#include "Opaques/OpaqueProc.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

Function::FunctionVariant Function::MakeFunctionVariant(Object obj)
{
	if (obj.mData.Type.GetPrimitiveType() == ObjectPrimitiveType::Lambda)
		return (Lambda)obj;
	else if (obj.mData.Type.GetPrimitiveType() == ObjectPrimitiveType::IntrinsicFunc)
		return (IntrinsicFunc)obj;
	else if (obj.Is(OpaqueProcFunc::symbolic_type()))
		return (OpaqueProcFunc)obj;
	else if (obj.Is(OpaqueConstructorFunc::symbolic_type()))
		return (OpaqueConstructorFunc)obj;
	else
	{
		cerr << "Class " << obj.GetDataClass().to_string() << " is not a function?" << endl;
		// TODO: customfunction
		throw bad_cast();
	}
}

Function::Function(FunctionVariant value) :
	mValue(move(value))
{
}

Function::Function(Object other) :
	mValue(MakeFunctionVariant(move(other)))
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
