#include "Context.hpp"

#include <boost/bimap/bimap.hpp>
#include <boost/bimap/unordered_set_of.hpp>
#include <boost/iostreams/device/file_descriptor.hpp>
#include <boost/iostreams/stream.hpp>

#include "Runtime.hpp"
#include "detail/LocalRuntime.hpp"
#include "Unicorn/Core/Symbolic/Codecs/IdCodec.hpp"

using namespace std;
using namespace boost::bimaps;
using namespace Unicorn::Utils;

using namespace Unicorn::Core;
using namespace Unicorn::Core::detail;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Codecs;

namespace
{
	bimap
	<
		unordered_set_of<shared_ptr<Interface>>,
		unordered_set_of<uint32_t>
	> gInterfaces;
}

const shared_ptr<Context> &Context::GetCurrent()
{
	static thread_local std::shared_ptr<Context> stCurrent = Runtime::GetCurrent();

	return stCurrent;
}

Symbol CurrentContext::GetSymbol(uint64_t index)
{
	uint32_t interfaceIndex = (index >> 32);

	const auto &interface = gInterfaces.right.at(interfaceIndex);
	return interface->GetSymbol(index & 0xffffffff);
}

uint64_t CurrentContext::GetSymbolIndex(Symbolic::Symbol symbol)
{
	return
		(uint64_t(gInterfaces.left.at(symbol.GetInterface())) << 32) |
		symbol.mHalfIndex;
}

shared_ptr<Interface> CurrentContext::ImportInterface(const Id &id)
{
	shared_ptr<LocalRuntime> localRuntime = LocalRuntime::GetInstance();

	scoped_lock lk { localRuntime->mSystemSocketMutex };
	stream<file_descriptor> systemSocket(file_descriptor(LocalRuntime::SystemSocketFd), file_descriptor_flags::never_close_handle);

	PrimtivieCodec<int>().Write(LocalRuntime::ImportInterfacePseudoTid, systemSocket);
	IdCodec().Write(id, systemSocket);
	flush(systemSocket);

	auto halfIndex = PrimtiveCodec<uint32_t>.Read(systemSocket);
	auto interface = shared_ptr<Interface>(new Interface(id, false));
	gInterfaces.left.insert(halfIndex, interface);

	return interface;
}

shared_ptr<Interface> CurrentContext::ExportInterface(const Id &id)
{
	shared_ptr<LocalRuntime> localRuntime = LocalRuntime::GetInstance();

	scoped_lock lk { localRuntime->mSystemSocketMutex };
	stream<file_descriptor> systemSocket(file_descriptor(LocalRuntime::SystemSocketFd), file_descriptor_flags::never_close_handle);

	PrimtivieCodec<int>().Write(LocalRuntime::ExportInterfacePseudoTid, systemSocket);
	IdCodec().Write(id, systemSocket);
	flush(systemSocket);

	auto halfIndex = PrimtiveCodec<uint32_t>.Read(systemSocket);
	auto interface = shared_ptr<Interface>(new Interface(id, true));
	gInterfaces.left.insert(halfIndex, interface);

	return interface;
}
