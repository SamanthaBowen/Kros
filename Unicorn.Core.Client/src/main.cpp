#include <iostream>

#include <fcntl.h>
#include <poll.h>
#include <unistd.h>

#include <Unicorn/Utils/Posix/PosixError.hpp>

#include "Unicorn/Core/detail/LocalRuntime.hpp"

using namespace std;

using namespace Unicorn::Utils::Posix;

int main(int argc, char **argv)
{
	cout << "Hello from Client!" << endl;

	// TODO: Countdown for and shutdown after 1 minute.

	return 0;
}
