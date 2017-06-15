#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>

#include <boost/uuid/nil_generator.hpp>

#include "Interface.hpp"

#include "Symbolic/Symbol.hpp"

#define UC_FAIL

#include "Symbolic/Expressions/Expressions.hpp"
//#include "Symbolic/Expressions/Access.hpp"
//#include "Symbolic/Expressions/Apply.hpp"
//#include "Symbolic/Expressions/Expression.hpp"
//#include "Symbolic/Expressions/ExpressionOf.hpp"
//#include "Symbolic/Expressions/Invoke.hpp"
//#include "Symbolic/Expressions/Root.hpp"
//#include "Symbolic/Expressions/SymbolOf.hpp"

#include "Symbolic/Common/Standard.hpp"

#include "Symbolic/Test/FileArchive.hpp"

using namespace std;
using namespace boost::uuids;
using namespace Unicorn::Utils;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Expressions;

static unordered_map<string, shared_ptr<Symbol>> gSymbolMap;

void AddSymbol(shared_ptr<Symbol> symbol)
{
	gSymbolMap[symbol->GetFullName()] = symbol;
}

shared_ptr<Expression> ProcessExpression(const char *&c);

int main()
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

shared_ptr<Access> ProcessAccess(const char *&c);
shared_ptr<Apply> ProcessApply(const char *&c);
shared_ptr<ExpressionOf> ProcessExpressionOf(const char *&c);
shared_ptr<Invoke> ProcessInvoke(const char *&c);
shared_ptr<Placeholder> ProcessPlaceholder(const char *&c);
shared_ptr<Root> ProcessRoot(const char *&c);
shared_ptr<SymbolOf> ProcessSymbolOf(const char *&c);

shared_ptr<Expression> ProcessExpression(const char *&c)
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

shared_ptr<Symbol> ProcessSymbol(const char *&c)
{
	char delimiter = c[0];

	if (delimiter == '\0')
		return nullptr;

	shared_ptr<Symbol> symbol = nullptr;

	const char *start = ++c;

	while (c[0] != '\0')
	{
		char t = (c++)[0];

		if (t == '.' || t == delimiter)
		{
			string symbolName = string(start, (c - 1) - start);

			shared_ptr<Symbol> subsymbol;

			if (symbol == nullptr)
				subsymbol = gSymbolMap[symbolName];
			else
				subsymbol = symbol->GetSubsymbol(symbolName);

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

shared_ptr<Access> ProcessAccess(const char *&c)
{
	auto &&container = ProcessExpression(c);
	auto &&member = ProcessSymbol(c);

	return make_shared<Access>(*container, member);
}

shared_ptr<Apply> ProcessApply(const char *&c)
{
	auto &&func = ProcessExpression(c);
	auto &&arg = ProcessExpression(c);

	return make_shared<Apply>(*func, *arg);
}

shared_ptr<ExpressionOf> ProcessExpressionOf(const char *&c)
{
	return make_shared<ExpressionOf>(*ProcessExpression(c));
}

shared_ptr<Invoke> ProcessInvoke(const char *&c)
{
	return make_shared<Invoke>(*ProcessExpression(c));
}

shared_ptr<Placeholder> ProcessPlaceholder(const char *&c)
{
	return make_shared<Placeholder>(ProcessSymbol(c));
}

shared_ptr<Root> ProcessRoot(const char *&c)
{
	return make_shared<Root>();
}

shared_ptr<SymbolOf> ProcessSymbolOf(const char *&c)
{
	return make_shared<SymbolOf>(ProcessSymbol(c));
}
