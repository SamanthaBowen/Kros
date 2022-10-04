#include "Function.hpp"

#include "OpaqueProc.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

Function::FunctionVariant Function::MakeFunctionVariant(Object obj)
{
	if (obj.mData.Type.GetPrimitiveType() == ObjectPrimitiveType::Lambda)
		return (Lambda)obj;
	else if (obj.Is(OpaqueProcFunc::symbolic_type()))
		return (OpaqueProcFunc)obj;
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

Object Function::Apply(const Object& arg) const
{
	if (const auto lambda = get_if<Lambda>(&mValue))
		return ThisContext::Evaluate(lambda->Substitute(Literal { move(arg) }));
	else if (const auto opaqueProcFunc = get_if<OpaqueProcFunc>(&mValue))
		return OpaqueProc { *opaqueProcFunc, arg };
	else
		throw logic_error("Internal Kros Error: Custom function types not yet supported.");
}
