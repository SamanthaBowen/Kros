#include <chrono>
#include <iostream>

#include <fcntl.h>
#include <poll.h>
#include <unistd.h>

#include <Unicorn/Utils/Posix/PosixError.hpp>

#include "Unicorn/Core/detail/LocalRuntime.hpp"

using namespace std;
using namespace std::chrono;

using namespace Unicorn::Utils::Posix;

int main(int argc, char **argv)
{
	constexpr int secondsToRun = 60;

	auto startTime = high_resolution_clock::now();
	int secondsLeft = secondsToRun;

	cout << "Hello from Client!" << endl;

	cout << secondsLeft << " Seconds Left" << endl;
	while (secondsLeft > 0)
	{
		int secondsLeftNew = secondsToRun - duration_cast<seconds>(high_resolution_clock::now() - startTime).count();

		while (secondsLeftNew < secondsLeft)
			cout << --secondsLeft << " Seconds Left" << endl;
	}

	return 0;
}
