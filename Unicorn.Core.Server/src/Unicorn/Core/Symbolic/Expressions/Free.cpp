#include "Free.hpp"

#include <iomanip>
#include <memory>

#include <Unicorn/Utils/combined_hash.hpp>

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

size_t Free::hash_code() const
{
	return combined_hash(ExpressionType::Free, mRemoteReference);
}

DEFINE_CLONE_OVERRIDES(Expression, Free);

utf8 Free::ToString() const
{
	stringstream strs;

	strs
		<< u8"¡free(["
		<< setfill('0') << setw(16) << mRemoteReference.Fragment
		<< ", "
		<< setfill('0') << setw(16) << mRemoteReference.LocalReference
		<< "])";

	return strs.str();
}

Expression::ExpressionType Free::GetType() const
{
	return ExpressionType::Free;
}

bool Free::PatternMatches
(
	const shared_ptr<const Expression> &expression,
	unordered_map<SymbolRef, shared_ptr<const Expression>> &placeholderValues
) const
{
	return equals(*expression);
}
