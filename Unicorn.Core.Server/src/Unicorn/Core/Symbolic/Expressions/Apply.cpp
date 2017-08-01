#include "Apply.hpp"

#include <memory>
#include <Unicorn/Utils/combined_hash.hpp>

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Core::Symbolic::Expressions;

Apply::Apply(const Expression &function, const Expression &argument) :
		mFunction(function.clone_shared()), mArgument(argument.clone_shared())
{
}

Apply::Apply(Expression &&function, Expression &&argument) :
	mFunction(move(function).clone_shared()), mArgument(move(argument).clone_shared())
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

size_t Apply::hash_code() const
{
	return combined_hash(ExpressionType::Apply, *mFunction, *mArgument);
}

DEFINE_CLONE_OVERRIDES(Expression, Apply);

string Apply::ToString() const
{
	return mFunction->ToString() + "(" + mArgument->ToString() + ")";
}

Expression::ExpressionType Apply::GetType() const
{
	return ExpressionType::Apply;
}

bool Apply::PatternMatches
(
	const shared_ptr<const Expression> &expression,
	unordered_map<shared_ptr<Symbol>, shared_ptr<const Expression>> &placeholderValues
) const
{
	if (ExpressionType::Apply == expression->GetType())
	{
		const Apply &otherApply = static_cast<const Apply &>(*expression);

		return
			mFunction->PatternMatches(otherApply.mFunction, placeholderValues) &&
			mArgument->PatternMatches(otherApply.mArgument, placeholderValues);
	}
	else
		return false;
}

size_t Apply::GetWriteSize() const
{
	return 1 + mFunction->GetWriteSize() + mArgument->GetWriteSize();
}
