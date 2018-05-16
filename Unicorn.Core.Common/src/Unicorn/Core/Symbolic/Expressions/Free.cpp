#include "Free.hpp"

#include <memory>
#include <Unicorn/Utils/Hash/hash.hpp>

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Symbolic::Expressions;

Free::Free(const RemoteReference &remoteReference) :
	mRemoteReference(remoteReference)
{
}

bool Free::equals(const Expression &other) const
{
	if (ExpressionType::Free == other.GetType())
	{
		const Free &otherFree = static_cast<const Free &>(other);

		return mRemoteReference == otherFree.mRemoteReference;
	}
	else
		return false;
}

bool Free::less_than(const Expression &other) const
{
	auto otherType = other.GetType();

	if (ExpressionType::Free == otherType)
	{
		const Free &otherFree = static_cast<const Free &>(other);

		return mRemoteReference < otherFree.mRemoteReference;
	}
	else
		return ExpressionType::Free < otherType;
}

size_t Free::hash_code() const
{
	return combined_hash(ExpressionType::Free, mRemoteReference);
}

DEFINE_CLONE_OVERRIDES(Expression, Free);

utf8 Free::ToString() const
{
	return u8"¡free(" + mRemoteReference.to_string() + ")";
}

Expression::ExpressionType Free::GetType() const
{
	return ExpressionType::Free;
}

poly_any<Expression> Free::Substituted(const Expression &oldExpression, const Expression &newExpression) const
{
	if (equals(oldExpression))
		return newExpression;
	else
		return *this;
}

bool Free::PatternMatches
(
	const Expression &expression,
	unordered_map<Symbol, shared_ptr<const Expression>> &placeholderValues
) const
{
	return equals(expression);
}
