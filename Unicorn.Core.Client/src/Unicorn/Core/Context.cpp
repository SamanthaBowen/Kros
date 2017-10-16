#include "Context.hpp"

#include <shared_mutex>

#include <boost/bimap/bimap.hpp>
#include <boost/bimap/unordered_set_of.hpp>
#include <boost/iostreams/device/file_descriptor.hpp>
#include <boost/iostreams/stream.hpp>

#include "Runtime.hpp"
#include "detail/RuntimeProtocol.hpp"

using namespace std;
using namespace boost::bimaps;
using namespace Unicorn::Utils;

using namespace Unicorn::Core;
using namespace Unicorn::Core::detail;
using namespace Unicorn::Core::Symbolic;

namespace
{
	bimap
	<
		unordered_set_of<shared_ptr<Interface>>,
		unordered_set_of<uint32_t>
	> gInterfaces;

	shared_mutex gInterfacesMutex;
}

const shared_ptr<Context> &Context::GetCurrent()
{
	static thread_local std::shared_ptr<Context> stCurrent = Runtime::GetCurrent();

	return stCurrent;
}

Symbol CurrentContext::GetSymbol(uint64_t index)
{
	shared_lock lk { gInterfacesMutex };

	uint32_t interfaceIndex = (index >> 32);

	const auto &interface = gInterfaces.right.at(interfaceIndex);
	return interface->GetSymbol(index & 0xffffffff);
}

uint64_t CurrentContext::GetSymbolIndex(Symbolic::Symbol symbol)
{
	shared_lock lk { gInterfacesMutex };

	return
		(uint64_t(gInterfaces.left.at(symbol.GetInterface())) << 32) |
		symbol.mHalfIndex;
}

shared_ptr<Interface> CurrentContext::ImportInterface(const Id &id)
{
	unique_lock lk { gInterfacesMutex };
	// TODO: Check if already imported?

	auto halfIndex = RuntimeProtocol::ImportInterface(id);
	auto interface = shared_ptr<Interface>(new Interface(id, false));
	gInterfaces.left.insert({interface, halfIndex});

	return interface;
}

shared_ptr<Interface> CurrentContext::ExportInterface(const Id &id)
{
	unique_lock lk { gInterfacesMutex };
	// TODO: Check if already imported?

	auto halfIndex = RuntimeProtocol::ExportInterface(id);
	auto interface = shared_ptr<Interface>(new Interface(id, true));
	gInterfaces.left.insert({interface, halfIndex});

	return interface;
}
