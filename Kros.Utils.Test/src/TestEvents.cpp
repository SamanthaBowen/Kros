/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include <iostream>
#include "Kros/Utils/Events/provider.hpp"

#include "TestEvents.hpp"

using namespace std;
using namespace Kros::Utils::Events;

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
