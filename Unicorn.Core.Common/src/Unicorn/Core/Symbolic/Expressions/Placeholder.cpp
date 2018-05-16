#include "Placeholder.hpp"

#include <string>
#include <Unicorn/Utils/Hash/hash.hpp>

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Symbolic::Expressions;

Placeholder::Placeholder(const Symbol &symbol) :
	mSymbol(symbol)
{
}

bool Placeholder::equals(const Expression &other) const
{
	if (ExpressionType::Placeholder == other.GetType())
	{
		const Placeholder &otherPlaceholder = static_cast<const Placeholder &>(other);

		return mSymbol == otherPlaceholder.mSymbol;
	}
	else
		return false;
}

bool Placeholder::less_than(const Expression &other) const
{
	auto otherType = other.GetType();

	if (ExpressionType::Placeholder == otherType)
	{
		const Placeholder &otherPlaceholder = static_cast<const Placeholder &>(other);

		return mSymbol < otherPlaceholder.mSymbol;
	}
	else
		return ExpressionType::Placeholder < otherType;
}

size_t Placeholder::hash_code() const
{
	return combined_hash(ExpressionType::Placeholder, mSymbol);
}

DEFINE_CLONE_OVERRIDES(Expression, Placeholder);

utf8 Placeholder::ToString() const
{
	if (mSymbol)
	{
		auto name = mSymbol.GetFullName();

		// HACK: Give utf8/utf32 a find_character function.
		if (static_cast<const string &>(name).find('.') == string::npos)
			return "_" + name;
		else
			return "_'" + name + "'";
	}
	else
		return "_ ";
}

Expression::ExpressionType Placeholder::GetType() const
{
	return ExpressionType::Placeholder;
}

poly_any<Expression> Placeholder::Substituted(const Expression &oldExpression, const Expression &newExpression) const
{
	if (equals(oldExpression))
		return newExpression;
	else
		return *this;
}

bool Placeholder::PatternMatches
(
	const Expression &expression,
	unordered_map<Symbol, shared_ptr<const Expression>> &placeholderValues
) const
{
	placeholderValues.insert(make_pair(mSymbol, expression.clone_shared()));
	return true;
}
