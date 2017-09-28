#include "Literal.hpp"

#include <memory>

#include <boost/core/demangle.hpp>
#include <boost/functional/hash.hpp>
#include <Unicorn/Utils/hash.hpp>

#include "Unicorn/Core/RemoteReference.hpp"
#include "Unicorn/Core/Symbolic/Codecs/RemoteReferenceCodec.hpp"

using namespace std;

using boost::any;
using boost::core::demangle;
using boost::hash_combine;
using boost::hash_range;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic::Codecs;
using namespace Unicorn::Core::Symbolic::Expressions;

bool Literal::equals(const Expression &other) const
{
	if (ExpressionType::Literal == other.GetType())
	{
		const Literal &otherLiteral = static_cast<const Literal &>(other);

		return (mObject == otherLiteral.mObject);
	}
	else
		return false;
}

bool Literal::less_than(const Expression &other) const
{
	auto otherType = other.GetType();

	if (ExpressionType::Literal == otherType)
	{
		const Literal &otherLiteral = static_cast<const Literal &>(other);

		return (mObject < otherLiteral.mObject);
	}
	else
		return ExpressionType::Literal < otherType;
}

size_t Literal::hash_code() const
{
	return combined_hash(ExpressionType::Literal, mObject);
}

DEFINE_CLONE_OVERRIDES(Expression, Literal);

utf8 Literal::ToString() const
{
	return mObject.to_string();
}

Expression::ExpressionType Literal::GetType() const
{
	return ExpressionType::Literal;
}

bool Literal::PatternMatches
(
	const Expression &expression,
	unordered_map<SymbolRef, shared_ptr<const Expression>> &placeholderValues
) const
{
	return equals(expression);
}
