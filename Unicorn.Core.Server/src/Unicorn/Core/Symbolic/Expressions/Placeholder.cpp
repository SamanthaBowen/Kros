#include "Placeholder.hpp"

#include <string>
#include <Unicorn/Utils/combined_hash.hpp>

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Core::Symbolic::Expressions;

Placeholder::Placeholder(shared_ptr<Symbol> symbol) :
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

size_t Placeholder::hash_code() const
{
	return combined_hash(ExpressionType::Placeholder, mSymbol);
}

DEFINE_CLONE_OVERRIDES(Expression, Placeholder);

string Placeholder::ToString() const
{
	if (mSymbol)
	{
		string name = mSymbol->GetFullName();

		if (name.find('.') == string::npos)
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

bool Placeholder::PatternMatches
(
	const shared_ptr<const Expression> &expression,
	unordered_map<shared_ptr<Symbol>, shared_ptr<const Expression>> &placeholderValues
) const
{
	placeholderValues.insert(make_pair(mSymbol, expression));
	return true;
}

size_t Placeholder::GetWriteSize() const
{
	return 1 + // TODO: Write Size of Symbol
}
