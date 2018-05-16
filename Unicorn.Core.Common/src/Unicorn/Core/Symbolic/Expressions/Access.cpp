#include "Access.hpp"

#include <string>
#include <Unicorn/Utils/Hash/hash.hpp>

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Symbolic::Expressions;

Access::Access(const Expression &container, const Symbol &member) :
	mContainer(container.clone_shared()),
	mMember(member)
{
}

Access::Access(Expression &&container, Symbol &&member) :
	mContainer(move(container).clone_shared()),
	mMember(move(member))
{
}

Access::Access(poly_any<Expression> &&container, Symbol &&member) :
	mContainer(move(container)->clone_shared()),
	mMember(move(member))
{
}

bool Access::equals(const Expression &other) const
{
	if (ExpressionType::Access == other.GetType())
	{
		const Access &otherAccess = static_cast<const Access &>(other);

		return mContainer->equals(*otherAccess.mContainer) && (mMember == otherAccess.mMember);
	}
	else
		return false;
}

bool Access::less_than(const Expression &other) const
{
	auto otherType = other.GetType();

	if (ExpressionType::Access == otherType)
	{
		const Access &otherAccess = static_cast<const Access &>(other);

		return (mContainer->equals(*otherAccess.mContainer)) ?
			(mContainer->less_than(*otherAccess.mContainer)) : (mMember < otherAccess.mMember);
	}
	else
		return ExpressionType::Access < otherType;
}

size_t Access::hash_code() const
{
	return combined_hash(ExpressionType::Access, *mContainer, mMember);
}

DEFINE_CLONE_OVERRIDES(Expression, Access);

utf8 Access::ToString() const
{
	if (mMember)
	{
		auto memberName = mMember.GetFullName();

		// HACK: Give utf8/utf32 a find_character function.
		if (static_cast<const string &>(memberName).find('.') == string::npos)
			return mContainer->ToString() + "." + memberName;
		else
			return mContainer->ToString() + ".'" + memberName + "'";
	}
	else
		return mContainer->ToString() + ".' '";
}

Expression::ExpressionType Access::GetType() const
{
	return ExpressionType::Access;
}

poly_any<Expression> Access::Substituted(const Expression &oldExpression, const Expression &newExpression) const
{
	if (equals(oldExpression))
		return newExpression;
	else
		return Access(mContainer->Substituted(oldExpression, newExpression), mMember);
}

bool Access::PatternMatches
(
	const Expression &expression,
	unordered_map<Symbol, shared_ptr<const Expression>> &placeholderValues
) const
{
	if (ExpressionType::Access == expression.GetType())
	{
		const Access &otherAccess = static_cast<const Access &>(expression);

		return mContainer->PatternMatches(*otherAccess.mContainer, placeholderValues) && (mMember == otherAccess.mMember);
	}
	else
		return false;
}
