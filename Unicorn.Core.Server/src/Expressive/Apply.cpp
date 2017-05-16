#include <memory>
#include "Apply.hpp"

using namespace Unicorn::Core::Expressive;

Apply::Apply(const Expression &function, const Expression &argument) :
		mFunction(function.clone_shared()), mArgument(argument.clone_shared())
{
}

Apply::Apply(Expression &&function, Expression &&argument) :
	mFunction(function.move_clone_shared()), mArgument(argument.move_clone_shared())
{
}

DEFINE_CLONE_OVERRIDES(Expression, Apply);

std::string Apply::ToString() const
{
	return mFunction->ToString() + "(" + mArgument->ToString() + ")";
}

Expression::ExpressionType Apply::GetType() const
{
	return ExpressionType::Apply;
}
