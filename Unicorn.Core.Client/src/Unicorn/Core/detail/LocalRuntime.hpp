#ifndef Unicorn_Core_detail_LocalRuntime_hpp
#define Unicorn_Core_detail_LocalRuntime_hpp

#include <memory>
#include <mutex>
#include <thread>
#include <queue>

#include <boost/thread/thread.hpp>

#include "Channel.hpp"
#include "RuntimeProtocol.hpp"
#include "Unicorn/Core/Runtime.hpp"

namespace Unicorn
{
namespace Core
{
	namespace CurrentContext
	{
		Symbolic::SymbolicObject EvaluateImpl(const Symbolic::Expressions::Expression &expression);
	}

	namespace detail
	{
		class Channel;

		class LocalRuntime :
			public Runtime
		{
			friend class Core::Context;
			friend class Core::Runtime;
			friend class Core::detail::Channel;
			friend Symbolic::SymbolicObject CurrentContext::EvaluateImpl(const Symbolic::Expressions::Expression &expression);
			friend uint32_t RuntimeProtocol::ImportInterface(const Utils::Id &id);
			friend uint32_t RuntimeProtocol::ExportInterface(const Utils::Id &id);
			friend uint32_t RuntimeProtocol::ImportSymbol(uint64_t supersymbolIndex, const Utils::Text::utf8 &name);
			friend uint32_t RuntimeProtocol::ExportSymbol(uint64_t supersymbolIndex, const Utils::Text::utf8 &name);

			public:
				static constexpr int SystemSocketFd = 3;
			private:
				static constexpr int ListenPseudoTid			= -0x1;
				static constexpr int ImportInterfacePseudoTid	= -0x2;
				static constexpr int ExportInterfacePseudoTid	= -0x3;
				static constexpr int ImportSymbolPseudoTid		= -0x4;
				static constexpr int ExportSymbolPseudoTid		= -0x5;

				static thread_local Channel tChannel;

				static std::shared_ptr<LocalRuntime> GetInstance();

				std::mutex mSystemSocketMutex;
				std::queue<boost::thread> mRemoteThreads;

				// Make sure this is declared last, since the function it runs assumes the LocalRuntime is full initialized.
				std::thread mSystemSocketThread;

				LocalRuntime();

				void RunSystemSocketThread();
				void RunRemoteThread();
				Symbolic::SymbolicObject RemoteEvaluateImpl(const Symbolic::Expressions::Expression &expression);
		};
	}
}
}

#endif
