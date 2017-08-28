#include "Literal.hpp"

#include <memory>
#include <Unicorn/Utils/combined_hash.hpp>

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Symbolic::Expressions;

Literal::Literal(pair<FormatTag, std::vector<char>> &&data) :
	mFormatTag(data.first),
	mData(move(data.second))
{
}

bool Literal::equals(const Expression &other) const
{
	if (ExpressionType::Literal == other.GetType())
	{
		const Literal &otherLiteral = static_cast<const Literal &>(other);

		return
			(mFormatTag == otherLiteral.mFormatTag) &&
			(mData == otherLiteral.mData);
	}
	else
		return false;
}

size_t Literal::hash_code() const
{
	// TODO: Implement
}

DEFINE_CLONE_OVERRIDES(Expression, Literal);

utf8 Literal::ToString() const
{
	// TODO: Implement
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
