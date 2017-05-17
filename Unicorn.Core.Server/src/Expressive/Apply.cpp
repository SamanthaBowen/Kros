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

bool Apply::equals(const Expression &other) const
{
	if (ExpressionType::Apply == other.GetType())
	{
		const Apply &otherApply = static_cast<const Apply &>(other);

		return mFunction->equals(*otherApply.mFunction) && mArgument->equals(*otherApply.mArgument);
	}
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
