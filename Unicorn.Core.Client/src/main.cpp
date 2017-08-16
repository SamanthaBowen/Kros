#include <iostream>

#include "Unicorn/Core/detail/LocalRuntime.hpp"

using namespace std;

int main(int argc, char **argv)
{
	cout << "Hello from Client!" << endl;

	int fromSys = Unicorn::Core::detail::LocalRuntime::tChannel.mFromSysFd;
	int toSys = Unicorn::Core::detail::LocalRuntime::tChannel.mToSysFd;
	cout << "C: " << fromSys << ", " << toSys << endl;

	return 0;
}
