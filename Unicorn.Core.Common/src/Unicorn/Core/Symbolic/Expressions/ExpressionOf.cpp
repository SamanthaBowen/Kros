#include "ExpressionOf.hpp"

#include <memory>
#include <Unicorn/Utils/Hash/hash.hpp>

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Symbolic::Expressions;

ExpressionOf::ExpressionOf(const Expression &expression) :
	mExpression(expression.clone_shared())
{
}

ExpressionOf::ExpressionOf(Expression &&expression) :
	mExpression(move(expression).clone_shared())
{
}

ExpressionOf::ExpressionOf(poly_any<Expression> &&expression) :
	mExpression(move(expression)->clone_shared())
{
}

bool ExpressionOf::equals(const Expression &other) const
{
	if (ExpressionType::ExpressionOf == other.GetType())
	{
		const ExpressionOf &otherExpressionOf = static_cast<const ExpressionOf &>(other);

		return mExpression->equals(*otherExpressionOf.mExpression);
	}
	else
		return false;
}

bool ExpressionOf::less_than(const Expression &other) const
{
	auto otherType = other.GetType();

	if (ExpressionType::ExpressionOf == otherType)
	{
		const ExpressionOf &otherExpressionOf = static_cast<const ExpressionOf &>(other);

		return mExpression->less_than(*otherExpressionOf.mExpression);
	}
	else
		return ExpressionType::ExpressionOf < otherType;
}

size_t ExpressionOf::hash_code() const
{
	return combined_hash(ExpressionType::ExpressionOf, *mExpression);
}

DEFINE_CLONE_OVERRIDES(Expression, ExpressionOf);

utf8 ExpressionOf::ToString() const
{
	return "expressionof(" + mExpression->ToString() + ")";
}

Expression::ExpressionType ExpressionOf::GetType() const
{
	return ExpressionType::ExpressionOf;
}

poly_any<Expression> ExpressionOf::Substituted(const Expression &oldExpression, const Expression &newExpression) const
{
	if (equals(oldExpression))
		return newExpression;
	else
		return *this;
}

bool ExpressionOf::PatternMatches
(
	const Expression &expression,
	unordered_map<Symbol, shared_ptr<const Expression>> &placeholderValues
) const
{
	return equals(expression);
}
