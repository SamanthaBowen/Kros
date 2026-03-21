#include <iostream>
#include <boost/uuid/nil_generator.hpp>
#include <Kros/Core/Contexts/Context.hpp>
#include <Kros/Core/Runtimes/Runtime.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueProcFunc.hpp>

#include "TextActivity.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Core;
using namespace Kros::TestApps;

namespace
{
	Id MakeId(utf8_view domain, utf8_view path)
	{
		static const auto nil = boost::uuids::nil_generator()();

		return Id { nil, domain + utf8(".") + path };
	}
}

int main(int argc, char **argv)
{
	Interface appInterface { MakeId(u8"dev.kros", u8"Kros.TestApps.Cli-TextActivity"), 1 };
	Symbol appActivityInitializerImplementationSymbol = Subsymbol { appInterface, "InitializerImplementation" };
	ThisAppInstance::NameOpaqueProcFunc(OpaqueProcFunc(&TextActivity::Initialize), appActivityInitializerImplementationSymbol);

	cout << "Running main()." << endl;
	ThisRuntime::WaitWhileProviding();
	cout << "WaitWhileProviding() done!" << endl;

	return EXIT_SUCCESS;
}
