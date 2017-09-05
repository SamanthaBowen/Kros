#include "ExpressionTest.hpp"

#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>

#include <boost/uuid/nil_generator.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Core/Symbolic/Interface.hpp"
#include "Unicorn/Core/Symbolic/SymbolRef.hpp"
#include "Unicorn/Core/Symbolic/Common/Standard.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Expressions.hpp"

#include "../Test/FileArchive.hpp"

using namespace std;
using namespace boost::uuids;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Expressions;

static unordered_map<utf8, SymbolRef> gSymbolMap;

static void AddSymbol(const SymbolRef &symbol)
{
	gSymbolMap.emplace(symbol.GetFullName(), symbol);
}

static shared_ptr<Expression> ProcessExpression(const char *&c);

int TestExpressions()
{
	cout << "Adding Symbols" << endl;
	AddSymbol(Common::Standard::symbol);

	/*{
		cout << "Printing Saved Expression" << endl;

		FileArchive fa;
		fa.AddInterface(Common::Standard::symbol);
		ifstream file("/home/sam/Syncs/Common/Mythreal/Software Development/Unicorn/Unicorn.Core.Server/SomeExpression.bin");

		file >> fa;
		auto expr = Expression::deserialize(fa);
		cout << expr->ToString() << endl;

		file.close();
	}*/

	cout << "Here we go..." << endl;

	string input;

	while (true)
	{
		cin >> input;

		if (input == "q")
			break;

		const char *c = input.c_str();
		auto &&expr = ProcessExpression(c);
		shared_ptr<Expression> exprSc = expr->clone_shared();
		unique_ptr<Expression> exprUc = expr->clone_unique();

		cout << expr->ToString() << endl;

		if ((*expr == *exprSc) && (*expr == *exprUc))
			cout << "all equal" << endl;
		else
			cout << "NOT all equal" << endl;

		hash<Expression> hasher;
		size_t hash = hasher(*expr);

		if ((hash == hasher(*exprSc) && (hash == hasher(*exprUc))))
			cout << "all hashes equal (" << hash << ')' << endl;
		else
			cout << "NOT all hashes equal (" << hash << ')' << endl;

		FileArchive fa;
		//ofstream file("/home/sam/Syncs/Common/Mythreal/Software Development/Unicorn/Unicorn.Core.Server/SomeExpression.bin");

		/*file <<*/ (fa << *expr);
		//file.close();
	}

	return 0;
}

static shared_ptr<Access> ProcessAccess(const char *&c);
static shared_ptr<Apply> ProcessApply(const char *&c);
static shared_ptr<ExpressionOf> ProcessExpressionOf(const char *&c);
static shared_ptr<Invoke> ProcessInvoke(const char *&c);
static shared_ptr<Placeholder> ProcessPlaceholder(const char *&c);
static shared_ptr<Root> ProcessRoot(const char *&c);
static shared_ptr<SymbolOf> ProcessSymbolOf(const char *&c);

static shared_ptr<Expression> ProcessExpression(const char *&c)
{
	while (c[0] != '\0')
	{
		char t = (c++)[0];

		switch (t)
		{
			case 'm':
				return ProcessAccess(c);
			case 'a':
				return ProcessApply(c);
			case 'e':
				return ProcessExpressionOf(c);
			case 'i':
				return ProcessInvoke(c);
			case 'p':
				return ProcessPlaceholder(c);
			case 'r':
				return ProcessRoot(c);
			case 's':
				return ProcessSymbolOf(c);
			case '(':
			case ')':
			case ',':
				break;
			default:
				return nullptr;
		}
	}

	return nullptr;
}

static SymbolRef ProcessSymbol(const char *&c)
{
	char delimiter = c[0];

	if (delimiter == '\0')
		return nullptr;

	SymbolRef symbol = nullptr;

	const char *start = ++c;

	while (c[0] != '\0')
	{
		char t = (c++)[0];

		if (t == '.' || t == delimiter)
		{
			// HACK: Use UTF8 throughout.
			auto symbolName = utf8(start, (c - 1) - start);

			SymbolRef subsymbol;

			if (symbol == nullptr)
				subsymbol = gSymbolMap[symbolName];
			else
				subsymbol = symbol.GetSubsymbol(symbolName);

			if (subsymbol)
			{
				symbol = subsymbol;

				if (t == delimiter)
					return symbol;
				else
					start = c;
			}
			else if (t == delimiter)
				return nullptr;
		}
	}

	return nullptr;
}

static shared_ptr<Access> ProcessAccess(const char *&c)
{
	auto &&container = ProcessExpression(c);
	auto &&member = ProcessSymbol(c);

	return make_shared<Access>(*container, member);
}

static shared_ptr<Apply> ProcessApply(const char *&c)
{
	auto &&func = ProcessExpression(c);
	auto &&arg = ProcessExpression(c);

	return make_shared<Apply>(*func, *arg);
}

static shared_ptr<ExpressionOf> ProcessExpressionOf(const char *&c)
{
	return make_shared<ExpressionOf>(*ProcessExpression(c));
}

static shared_ptr<Invoke> ProcessInvoke(const char *&c)
{
	return make_shared<Invoke>(*ProcessExpression(c));
}

static shared_ptr<Placeholder> ProcessPlaceholder(const char *&c)
{
	return make_shared<Placeholder>(ProcessSymbol(c));
}

static shared_ptr<Root> ProcessRoot(const char *&c)
{
	return make_shared<Root>();
}

static shared_ptr<SymbolOf> ProcessSymbolOf(const char *&c)
{
	return make_shared<SymbolOf>(ProcessSymbol(c));
}
