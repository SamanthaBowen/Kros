#include <iostream>
#include <string>

#include "Expressive/Apply.hpp"
#include "Expressive/Expression.hpp"
#include "Expressive/ExpressionOf.hpp"
#include "Expressive/Invoke.hpp"
#include "Expressive/Root.hpp"

using namespace std;
using namespace Unicorn::Core::Expressive;

shared_ptr<Expression> ProcessExpression(const char *&c);

int main()
{
	cout << "Here we go..." << endl;

	string input;

	while (input != "q")
	{
		cin >> input;

		const char *c = input.c_str();
		auto &&expr = ProcessExpression(c);

		cout << expr->ToString() << endl;
		cout << expr->clone_shared()->ToString() << endl;
		cout << expr->clone_unique()->ToString() << endl;
	}

	return 0;
}

shared_ptr<Apply> ProcessApply(const char *&c);
shared_ptr<ExpressionOf> ProcessExpressionOf(const char *&c);
shared_ptr<Invoke> ProcessInvoke(const char *&c);
shared_ptr<Root> ProcessRoot(const char *&c);

shared_ptr<Expression> ProcessExpression(const char *&c)
{
	while (c[0] != '\0')
	{
		char t = (c++)[0];

		switch (t)
		{
			case 'a':
				return ProcessApply(c);
			case 'e':
				return ProcessExpressionOf(c);
			case 'i':
				return ProcessInvoke(c);
			case 'r':
				return ProcessRoot(c);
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

shared_ptr<Root> ProcessRoot(const char *&c)
{
	return make_shared<Root>();
}
