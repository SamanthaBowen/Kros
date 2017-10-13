#include "RuntimeProtocol.hpp"

#include "LocalRuntime.hpp"
#include "Unicorn/Core/Symbolic/Codecs/IdCodec.hpp"
#include "Unicorn/Core/Symbolic/Codecs/PrimitiveCodec.hpp"
#include "Unicorn/Core/Symbolic/Codecs/Utf8Codec.hpp"

using namespace std;

using namespace Unicorn::Core::detail;
using namespace Unicorn::Core::Symbolic::Codecs;

uint32_t RuntimeProtocol::ImportInterface(const Utils::Id &id)
{
	shared_ptr<LocalRuntime> localRuntime = LocalRuntime::GetInstance();

	scoped_lock lk { localRuntime->mSystemSocketMutex };
	auto &systemSocketStream = localRuntime->mSystemSocketStream;

	PrimitiveCodec<int>().Write(LocalRuntime::ImportInterfacePseudoTid, systemSocketStream);
	IdCodec().Write(id, systemSocketStream);
	flush(systemSocketStream);

	return PrimitiveCodec<uint32_t>().Read<uint32_t>(systemSocketStream);
}

uint32_t RuntimeProtocol::ExportInterface(const Utils::Id &id)
{
	shared_ptr<LocalRuntime> localRuntime = LocalRuntime::GetInstance();

	scoped_lock lk { localRuntime->mSystemSocketMutex };
	auto &systemSocketStream = localRuntime->mSystemSocketStream;

	PrimitiveCodec<int>().Write(LocalRuntime::ExportInterfacePseudoTid, systemSocketStream);
	IdCodec().Write(id, systemSocketStream);
	flush(systemSocketStream);

	return PrimitiveCodec<uint32_t>().Read<uint32_t>(systemSocketStream);
}

uint32_t RuntimeProtocol::ImportSymbol(uint64_t supersymbolIndex, const Utils::Text::utf8 &name)
{
	shared_ptr<LocalRuntime> localRuntime = LocalRuntime::GetInstance();

	scoped_lock lk { localRuntime->mSystemSocketMutex };
	auto &systemSocketStream = localRuntime->mSystemSocketStream;

	PrimitiveCodec<int>().Write(LocalRuntime::ImportSymbolPseudoTid, systemSocketStream);
	PrimitiveCodec<uint64_t>().Write(supersymbolIndex, systemSocketStream);
	Utf8Codec<PrimitiveCodec<size_t>>().Write(name, systemSocketStream);
	flush(systemSocketStream);

	return PrimitiveCodec<uint32_t>().Read<uint32_t>(systemSocketStream);
}

uint32_t RuntimeProtocol::ExportSymbol(uint64_t supersymbolIndex, const Utils::Text::utf8 &name)
{
	shared_ptr<LocalRuntime> localRuntime = LocalRuntime::GetInstance();

	scoped_lock lk { localRuntime->mSystemSocketMutex };
	auto &systemSocketStream = localRuntime->mSystemSocketStream;

	PrimitiveCodec<int>().Write(LocalRuntime::ExportSymbolPseudoTid, systemSocketStream);
	PrimitiveCodec<uint64_t>().Write(supersymbolIndex, systemSocketStream);
	Utf8Codec<PrimitiveCodec<size_t>>().Write(name, systemSocketStream);
	flush(systemSocketStream);

	return PrimitiveCodec<uint32_t>().Read<uint32_t>(systemSocketStream);
}
