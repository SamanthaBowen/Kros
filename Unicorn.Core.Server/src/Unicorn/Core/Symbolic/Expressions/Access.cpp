#include "Access.hpp"

#include <string>
#include <Unicorn/Utils/combined_hash.hpp>

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Core::Symbolic::Expressions;

Access::Access(const Expression &container, shared_ptr<Symbol> member) :
	mContainer(container.clone_shared()),
	mMember(member)
{
}

Access::Access(Expression &&container, shared_ptr<Symbol> member) :
	mContainer(move(container).clone_shared()),
	mMember(member)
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

size_t Access::hash_code() const
{
	return combined_hash(ExpressionType::Access, *mContainer, mMember);
}

DEFINE_CLONE_OVERRIDES(Expression, Access);

string Access::ToString() const
{
	if (mMember)
	{
		string memberName = mMember->GetFullName();

		if (memberName.find('.') == string::npos)
			return mContainer->ToString() + '.' + mMember->GetFullName();
		else
			return mContainer->ToString() + ".'" + mMember->GetFullName() + "'";
	}
	else
		return mContainer->ToString() + ".' '";
}

Expression::ExpressionType Access::GetType() const
{
	return ExpressionType::Access;
}

bool Access::PatternMatches
(
	const std::shared_ptr<const Expression> &expression,
	unordered_map<shared_ptr<Symbol>, shared_ptr<const Expression>> &placeholderValues
) const
{
	if (ExpressionType::Access == expression->GetType())
	{
		const Access &otherAccess = static_cast<const Access &>(*expression);

		return mContainer->PatternMatches(otherAccess.mContainer, placeholderValues) && (mMember == otherAccess.mMember);
	}
	else
		return false;
}

size_t Access::GetWriteSize() const
{
	return 1 + mContainer->GetWriteSize() + /* TODO: Get Write Size of Symbol */
}
