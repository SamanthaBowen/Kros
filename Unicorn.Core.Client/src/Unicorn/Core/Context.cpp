#include "Context.hpp"

#include <boost/bimap/bimap.hpp>
#include <boost/bimap/unordered_set_of.hpp>

#include "Runtime.hpp"

using namespace std;
using namespace boost::bimaps;
using namespace Unicorn::Utils;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;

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
	// TODO: scoped_lock lk { SocketLock };
	// TODO: Socket.Write(ImportInterface, id.Uuid)
	// TODO: auto halfIndex = Socket.Read(uint32)
	auto interface = shared_ptr<Interface>(new Interface(id, false));
	// TODO: gInterfaces.left.insert(halfIndex, interface);
	return interface;
}

shared_ptr<Interface> CurrentContext::ExportInterface(const Id &id)
{
	// TODO: scoped_lock lk { SocketLock };
	// TODO: Socket.Write(ExportInterface, id.Uuid, id.Rdn)
	// TODO: auto halfIndex = Socket.Read(uint32)
	auto interface = shared_ptr<Interface>(new Interface(id, true));
	// TODO: gInterfaces.left.insert(halfIndex, interface);
	return interface;
}
