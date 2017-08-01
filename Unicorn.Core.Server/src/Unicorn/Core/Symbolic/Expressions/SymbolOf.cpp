#include "SymbolOf.hpp"

#include <string>
#include <Unicorn/Utils/combined_hash.hpp>

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Core::Symbolic::Expressions;

SymbolOf::SymbolOf(shared_ptr<Symbol> symbol) :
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

size_t SymbolOf::hash_code() const
{
	return combined_hash(ExpressionType::SymbolOf, mSymbol);
}

DEFINE_CLONE_OVERRIDES(Expression, SymbolOf);

string SymbolOf::ToString() const
{
	if (mSymbol)
		return "symbolof(" + mSymbol->GetFullName() + ')';
	else
		return "symbolof( )";
}

Expression::ExpressionType SymbolOf::GetType() const
{
	return ExpressionType::SymbolOf;
}

bool SymbolOf::PatternMatches
(
	const shared_ptr<const Expression> &expression,
	unordered_map<shared_ptr<Symbol>, shared_ptr<const Expression>> &placeholderValues
) const
{
	return equals(*expression);
}

size_t SymbolOf::GetWriteSize() const
{
	return 1 + // TODO: Write Size of Symbol
}
