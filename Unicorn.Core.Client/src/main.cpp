#include <iostream>

#include "Unicorn/Core/detail/LocalRuntime.hpp"

using namespace std;

int main(int argc, char **argv)
{
	// TODO: Figure out where, when, and why this process gets renamed from "Unicorn.Core.Client" to "6".

	cout << "Hello from Client!" << endl;

	int fromSys = Unicorn::Core::detail::LocalRuntime::tChannel.mFromSysFd;
	int toSys = Unicorn::Core::detail::LocalRuntime::tChannel.mToSysFd;
	cout << "C: " << fromSys << ", " << toSys << endl;

	return 0;
}
