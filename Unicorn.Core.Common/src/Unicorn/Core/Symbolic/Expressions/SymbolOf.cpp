#include "SymbolOf.hpp"

#include <string>
#include <Unicorn/Utils/Hash/hash.hpp>

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Symbolic::Expressions;

SymbolOf::SymbolOf(const Symbol &symbol) :
	mSymbol(symbol)
{
}

bool SymbolOf::equals(const Expression &other) const
{
	if (ExpressionType::SymbolOf == other.GetType())
	{
		const SymbolOf &otherSymbolOf = static_cast<const SymbolOf &>(other);

		return mSymbol == otherSymbolOf.mSymbol;
	}
	else
		return false;
}

bool SymbolOf::less_than(const Expression &other) const
{
	auto otherType = other.GetType();

	if (ExpressionType::SymbolOf == otherType)
	{
		const SymbolOf &otherSymbolOf = static_cast<const SymbolOf &>(other);

		return mSymbol < otherSymbolOf.mSymbol;
	}
	else
		return ExpressionType::SymbolOf < otherType;
}

size_t SymbolOf::hash_code() const
{
	return combined_hash(ExpressionType::SymbolOf, mSymbol);
}

DEFINE_CLONE_OVERRIDES(Expression, SymbolOf);

utf8 SymbolOf::ToString() const
{
	if (mSymbol)
		return "symbolof(" + mSymbol.GetFullName() + ")";
	else
		return "symbolof( )";
}

Expression::ExpressionType SymbolOf::GetType() const
{
	return ExpressionType::SymbolOf;
}

poly_any<Expression> SymbolOf::Substituted(const Expression &oldExpression, const Expression &newExpression) const
{
	if (equals(oldExpression))
		return newExpression;
	else
		return *this;
}

bool SymbolOf::PatternMatches
(
	const Expression &expression,
	unordered_map<Symbol, shared_ptr<const Expression>> &placeholderValues
) const
{
	return equals(expression);
}
