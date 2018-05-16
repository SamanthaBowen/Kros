#include "Throw.hpp"

#include <memory>
#include <Unicorn/Utils/Hash/hash.hpp>

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Symbolic::Expressions;

Throw::Throw(const Expression &exception) :
	mException(exception.clone_shared())
{
}

Throw::Throw(Expression &&exception) :
	mException(move(exception).clone_shared())
{
}

Throw::Throw(poly_any<Expression> &&exception) :
	mException(move(exception)->clone_shared())
{
}

bool Throw::equals(const Expression &other) const
{
	if (ExpressionType::Throw == other.GetType())
	{
		const Throw &otherThrow = static_cast<const Throw &>(other);

		return mException->equals(*otherThrow.mException);
	}
	else
		return false;
}

bool Throw::less_than(const Expression &other) const
{
	auto otherType = other.GetType();

	if (ExpressionType::Throw == otherType)
	{
		const Throw &otherThrow = static_cast<const Throw &>(other);

		return mException->less_than(*otherThrow.mException);
	}
	else
		return ExpressionType::Throw < otherType;
}

size_t Throw::hash_code() const
{
	return combined_hash(ExpressionType::Throw, *mException);
}

DEFINE_CLONE_OVERRIDES(Expression, Throw);

utf8 Throw::ToString() const
{
	return u8"¡throw(" + mException->ToString() + ")";
}

Expression::ExpressionType Throw::GetType() const
{
	return ExpressionType::Throw;
}

poly_any<Expression> Throw::Substituted(const Expression &oldExpression, const Expression &newExpression) const
{
	if (equals(oldExpression))
		return newExpression;
	else
		return Throw(mException->Substituted(oldExpression, newExpression));
}

bool Throw::PatternMatches
(
	const Expression &expression,
	unordered_map<Symbol, shared_ptr<const Expression>> &placeholderValues
) const
{
	if (ExpressionType::Throw == expression.GetType())
	{
		const Throw &otherThrow = static_cast<const Throw &>(expression);

		return mException->PatternMatches(*otherThrow.mException, placeholderValues);
	}
	else
		return false;
}
