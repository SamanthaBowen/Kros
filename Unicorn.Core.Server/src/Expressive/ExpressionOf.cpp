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

DEFINE_CLONE_OVERRIDES(Expression, ExpressionOf);

std::string ExpressionOf::ToString() const
{
	return "expressionof(" + mExpression->ToString() + ")";
}

Expression::ExpressionType ExpressionOf::GetType() const
{
	return ExpressionType::ExpressionOf;
}
