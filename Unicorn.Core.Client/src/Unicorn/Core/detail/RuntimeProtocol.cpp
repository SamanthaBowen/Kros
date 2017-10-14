#include "RuntimeProtocol.hpp"

#include <vector>
#include <sys/socket.h>

#include <Unicorn/Utils/Posix/PosixError.hpp>

#include "LocalRuntime.hpp"
#include "Unicorn/Core/Symbolic/Codecs/IdCodec.hpp"
#include "Unicorn/Core/Symbolic/Codecs/PrimitiveCodec.hpp"
#include "Unicorn/Core/Symbolic/Codecs/Utf8Codec.hpp"

using namespace std;

using namespace Unicorn::Utils::Posix;

using namespace Unicorn::Core::detail;
using namespace Unicorn::Core::Symbolic::Codecs;

namespace
{
	template <typename T>
	inline void Read(T &obj)
	{
		check(read(LocalRuntime::SystemSocketFd, &obj, sizeof(T)));
	}

	template <typename T>
	inline void Write(const T &obj)
	{
		check(write(LocalRuntime::SystemSocketFd, &obj, sizeof(T)));
	}

	template <typename T>
	inline T Read()
	{
		T val;

		Read<T>(val);
		return val;
	}
}

uint32_t RuntimeProtocol::ImportInterface(const Utils::Id &id)
{
	shared_ptr<LocalRuntime> localRuntime = LocalRuntime::GetInstance();
	scoped_lock lk { localRuntime->mSystemSocketMutex };

	Write(LocalRuntime::ImportInterfacePseudoTid);

	vector<char> message;
	message.reserve(IdCodec().GetWriteSize(id));
	IdCodec().Write(id, message);

	size_t messageSize = message.size();
	Write(messageSize);
	write(LocalRuntime::SystemSocketFd, message.data(), message.size());

	uint32_t halfIndex;
	Read(halfIndex);

	cout << "Imported " << id.to_string() << "!" << endl;

	return halfIndex;
}

uint32_t RuntimeProtocol::ExportInterface(const Utils::Id &id)
{
	shared_ptr<LocalRuntime> localRuntime = LocalRuntime::GetInstance();
	scoped_lock lk { localRuntime->mSystemSocketMutex };

	Write(LocalRuntime::ExportInterfacePseudoTid);

	vector<char> message;
	message.reserve(IdCodec().GetWriteSize(id));
	IdCodec().Write(id, message);

	size_t messageSize = message.size();
	Write(messageSize);
	write(LocalRuntime::SystemSocketFd, message.data(), message.size());

	uint32_t halfIndex;
	Read(halfIndex);

	return halfIndex;
}

uint32_t RuntimeProtocol::ImportSymbol(uint64_t supersymbolIndex, const Utils::Text::utf8 &name)
{
	shared_ptr<LocalRuntime> localRuntime = LocalRuntime::GetInstance();
	scoped_lock lk { localRuntime->mSystemSocketMutex };

	Write(LocalRuntime::ImportSymbolPseudoTid);

	vector<char> message;
	message.reserve(PrimitiveCodec<uint64_t>().GetWriteSize(supersymbolIndex) + Utf8Codec().GetWriteSize(name));
	PrimitiveCodec<uint64_t>().Write(supersymbolIndex, message);
	Utf8Codec<PrimitiveCodec<size_t>>().Write(name, message);

	size_t messageSize = message.size();
	Write(messageSize);
	write(LocalRuntime::SystemSocketFd, message.data(), message.size());

	return Read<uint32_t>();
}

uint32_t RuntimeProtocol::ExportSymbol(uint64_t supersymbolIndex, const Utils::Text::utf8 &name)
{
	shared_ptr<LocalRuntime> localRuntime = LocalRuntime::GetInstance();
	scoped_lock lk { localRuntime->mSystemSocketMutex };

	Write(LocalRuntime::ExportSymbolPseudoTid);

	vector<char> message;
	message.reserve(PrimitiveCodec<uint64_t>().GetWriteSize(supersymbolIndex) + Utf8Codec().GetWriteSize(name));
	PrimitiveCodec<uint64_t>().Write(supersymbolIndex, message);
	Utf8Codec<PrimitiveCodec<size_t>>().Write(name, message);

	size_t messageSize = message.size();
	Write(messageSize);
	write(LocalRuntime::SystemSocketFd, message.data(), message.size());

	return Read<uint32_t>();
}
