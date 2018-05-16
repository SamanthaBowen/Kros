#include "Apply.hpp"

#include <memory>
#include <Unicorn/Utils/Hash/hash.hpp>

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Symbolic::Expressions;

Apply::Apply(const Expression &function, const Expression &argument) :
		mFunction(function.clone_shared()), mArgument(argument.clone_shared())
{
}

Apply::Apply(Expression &&function, Expression &&argument) :
	mFunction(move(function).clone_shared()), mArgument(move(argument).clone_shared())
{
}

Apply::Apply(poly_any<Expression> &&function, poly_any<Expression> &&argument) :
	mFunction(move(function)->clone_shared()), mArgument(move(argument)->clone_shared())
{
}

bool Apply::equals(const Expression &other) const
{
	if (ExpressionType::Apply == other.GetType())
	{
		const Apply &otherApply = static_cast<const Apply &>(other);

		return mFunction->equals(*otherApply.mFunction) && mArgument->equals(*otherApply.mArgument);
	}
	else
		return false;
}

bool Apply::less_than(const Expression &other) const
{
	auto otherType = other.GetType();

	if (ExpressionType::Apply == otherType)
	{
		const Apply &otherApply = static_cast<const Apply &>(other);

		return (mFunction->equals(*otherApply.mFunction)) ?
			(mFunction->less_than(*otherApply.mFunction)) : (mArgument->less_than(*otherApply.mArgument));
	}
	else
		return ExpressionType::Apply < otherType;
}

size_t Apply::hash_code() const
{
	return combined_hash(ExpressionType::Apply, *mFunction, *mArgument);
}

DEFINE_CLONE_OVERRIDES(Expression, Apply);

utf8 Apply::ToString() const
{
	return mFunction->ToString() + "(" + mArgument->ToString() + ")";
}

Expression::ExpressionType Apply::GetType() const
{
	return ExpressionType::Apply;
}

poly_any<Expression> Apply::Substituted(const Expression &oldExpression, const Expression &newExpression) const
{
	if (equals(oldExpression))
		return newExpression;
	else
		return Apply(mFunction->Substituted(oldExpression, newExpression), mArgument->Substituted(oldExpression, newExpression));
}

bool Apply::PatternMatches
(
	const Expression &expression,
	unordered_map<Symbol, shared_ptr<const Expression>> &placeholderValues
) const
{
	if (ExpressionType::Apply == expression.GetType())
	{
		const Apply &otherApply = static_cast<const Apply &>(expression);

		return
			mFunction->PatternMatches(*otherApply.mFunction, placeholderValues) &&
			mArgument->PatternMatches(*otherApply.mArgument, placeholderValues);
	}
	else
		return false;
}
