#include "ExpressionOf.hpp"

#include <memory>
#include <Unicorn/Utils/combined_hash.hpp>

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Core::Symbolic::Expressions;

ExpressionOf::ExpressionOf(const Expression &expression) :
	mExpression(expression.clone_shared())
{
}

ExpressionOf::ExpressionOf(Expression &&expression) :
	mExpression(move(expression).clone_shared())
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

size_t ExpressionOf::hash_code() const
{
	return combined_hash(ExpressionType::ExpressionOf, *mExpression);
}

DEFINE_CLONE_OVERRIDES(Expression, ExpressionOf);

string ExpressionOf::ToString() const
{
	return "expressionof(" + mExpression->ToString() + ")";
}

Expression::ExpressionType ExpressionOf::GetType() const
{
	return ExpressionType::ExpressionOf;
}

bool ExpressionOf::PatternMatches
(
	const shared_ptr<const Expression> &expression,
	unordered_map<shared_ptr<Symbol>, shared_ptr<const Expression>> &placeholderValues
) const
{
	return equals(*expression);
}

size_t ExpressionOf::GetWriteSize() const
{
	return 1 + mExpression->GetWriteSize();
}
