#include <iostream>
#include "Unicorn/Utils/Events/provider.hpp"

#include "TestEvents.hpp"

using namespace std;
using namespace Unicorn::Utils::Events;

void Add47(int *x)
{
	*x += 47;
}

void Sub5(int *x)
{
	*x -= 5;
}

bool TestEvents()
{
	provider<void(int *)> p;
	event<void(int *)> &e(p);
	int x = 0;

	auto &&subA = e.subscribe(Add47);
	{
		auto &&subB = e.subscribe(Sub5);

		cout << "Invoking Event" << endl;
		p(&x);
		cout << "TODO: Assert " << x << " = 42" << endl;
	}

	x = 0;

	cout << "Invoking Event" << endl;
	p(&x);
	cout << "TODO: Assert " << x << " = 47" << endl;

	return true;
}
