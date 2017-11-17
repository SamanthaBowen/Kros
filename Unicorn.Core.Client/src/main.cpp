#include <chrono>
#include <iostream>

#include <fcntl.h>
#include <poll.h>
#include <unistd.h>

#include <boost/uuid/nil_generator.hpp>

#include <Unicorn/Utils/Posix/PosixError.hpp>

#include "Unicorn/Core/detail/LocalRuntime.hpp"
#include "Unicorn/Core/Symbolic/Common/Standard.hpp"

using namespace std;
using namespace std::chrono;

using namespace boost::uuids;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Posix;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Expressions;

int main(int argc, char **argv)
{
	constexpr int secondsToRun = 10;

	auto startTime = high_resolution_clock::now();
	int secondsLeft = 0;

	cout << "Hello from Client!" << endl;

	const auto &objectSymbol = Common::Standard::interface->GetInterfaceSymbol().GetSubsymbol("object");
	cout << objectSymbol.GetFullName() << endl;

	const auto &rootNamespace = CurrentContext::Evaluate<Namespace>(Root());

	cout << "(rootNamespace != null) = " << (rootNamespace != Namespace()) << endl;

	/*
	auto exportedInterface = CurrentContext::ExportInterface(Id(nil_uuid(), "com.example.Derp"));
	exportedInterface->GetInterfaceSymbol().GetOrCreateSubsymbol("Llama");

	const auto &derpLlamaSymbol = exportedInterface->GetInterfaceSymbol().GetSubsymbol("Llama");
	cout << derpLlamaSymbol.GetFullName() << endl;
	*/

	secondsLeft = CurrentContext::Evaluate<int>(Literal(secondsToRun));

	cout << secondsLeft << " Seconds Left" << endl;
	while (secondsLeft > 0)
	{
		int secondsLeftNew = secondsToRun - duration_cast<seconds>(high_resolution_clock::now() - startTime).count();

		while (secondsLeftNew < secondsLeft)
			cout << --secondsLeft << " Seconds Left" << endl;
	}

	return 0;
}
