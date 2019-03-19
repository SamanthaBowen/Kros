#include "TestInvertible.hpp"

#include <iostream>

#include <Unicorn/Utils/Invertible/expr.hpp>
#include <Unicorn/Utils/Invertible/invertible_operation.hpp>

using namespace std;
using namespace Unicorn::Utils;

bool TestInvertible()
{
	int x = 0;
	auto e = expr(x);

	/*
	switch_(e)
	(
		case_<0, 1>(),
		case_<1, 2>(),
		case_<2, 0>()
	)
	*/

	auto op =
		invertible_operation<int(int)>
		(
			mapping
			(
				pair(0, 1),
				pair(1, 2),
				pair(2, 0)
			)
		);

	cout << boolalpha;
	cout << "(inverse(op)(2) == 1)" << endl;
	cout << "TODO: Assert " << (inverse(op)(2) == 1) << endl;

	return (inverse(op)(2) == 1);
}
