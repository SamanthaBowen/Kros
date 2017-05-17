#include <memory>
#include "ExpressionOf.hpp"

using namespace Unicorn::Core::Expressive;

ExpressionOf::ExpressionOf(const Expression &expression) :
	mExpression(expression.clone_shared())
{
}

ExpressionOf::ExpressionOf(Expression &&expression) :
	mExpression(expression.move_clone_shared())
{
}

bool ExpressionOf::equals(const Expression &other) const
{
	if (ExpressionType::ExpressionOf == other.GetType())
	{
		const ExpressionOf &otherExpressionOf = static_cast<const ExpressionOf &>(other);

		return mExpression->equals(*otherExpressionOf.mExpression);
	}
}

DEFINE_CLONE_OVERRIDES(Expression, ExpressionOf);

std::string ExpressionOf::ToString() const
{
	return "expressionof(" + mExpression->ToString() + ")";
}

Expression::ExpressionType ExpressionOf::GetType() const
{
	return ExpressionType::ExpressionOf;
}
