#ifndef Unicorn_Core_Native_NativeRuntime_hpp
#define Unicorn_Core_Native_NativeRuntime_hpp

#include <config.hpp>

#include <array>
#include <future>
#include <memory>
#include <thread>
#include <vector>
#include <queue>

#include <boost/iostreams/device/file_descriptor.hpp>
#include <boost/iostreams/stream.hpp>
#include <boost/lockfree/queue.hpp>
#include <boost/smart_ptr/shared_ptr.hpp>
#include <boost/thread/thread.hpp>
#include <boost/thread/tss.hpp>

#include <Unicorn/Utils/Text/utf.hpp>
#include <Unicorn/Utils/Threadsafe/threadsafe_queue.hpp>

#include "Unicorn/Core/Runtime.hpp"

namespace Unicorn
{
namespace Core
{
namespace Native
{
	namespace detail
	{
		class Channel;
	}

	class NativeRuntime :
		public Runtime
	{
		friend class detail::Channel;

		public:
			static const std::array<int, 3> ReservedFileDescriptors;

			NativeRuntime(Utils::Text::utf8 &&executablePath, std::vector<Utils::Text::utf8> &&args, std::vector<Utils::Text::utf8> &&environment);
			NativeRuntime(Utils::Text::utf8 &&executablePath, std::vector<Utils::Text::utf8> &&args, const std::vector<Utils::Text::utf8> &environment);
			virtual ~NativeRuntime();
		protected:
			virtual bool TryLocalEvaluateImpl(const Symbolic::Expressions::Expression &expression, Symbolic::SymbolicObject &result) override final;
		private:
			using fd_t = int;

			static constexpr int SystemSocketFd = 3;

			static constexpr int ListenPseudoTid			= -0x1;
			static constexpr int ImportInterfacePseudoTid	= -0x2;
			static constexpr int ExportInterfacePseudoTid	= -0x3;
			static constexpr int ImportSymbolPseudoTid		= -0x4;
			static constexpr int ExportSymbolPseudoTid		= -0x5;

			// TODO: NativeModule
			fd_t mExecutableFd;
			std::vector<Utils::Text::utf8> mArgs;
			std::vector<Utils::Text::utf8> mEnvironment;

			pid_t mPid;

			// The Socket is used to receive TIDs of new client threads and send FD rights to new pipes.
			std::thread mSocketThread;
			fd_t mSocketFd;

			Utils::Threadsafe::threadsafe_queue<std::promise<detail::Channel>> mRemoteChannelRequests;
			boost::thread_specific_ptr<detail::Channel> mChannelPtr;
			Utils::Threadsafe::threadsafe_queue<boost::thread> mLocalChannelThreads;

			virtual void HandleStart() override;
			virtual void HandleStop() override;

			void Run();
			void RunSocketThread();
			void RunLocalThread(pid_t tid);

			void HandleImportInterface();
			void HandleExportInterface();
			void HandleImportSymbol();
			void HandleExportSymbol();

			detail::Channel &GetChannel();
	};

	inline constexpr std::array<int, 3> NativeRuntime::ReservedFileDescriptors = {3, 4, 5};

	inline NativeRuntime::NativeRuntime
	(
		Utils::Text::utf8 &&executablePath,
		std::vector<Utils::Text::utf8> &&args,
		const std::vector<Utils::Text::utf8> &environment
	) :
		NativeRuntime(std::move(executablePath), std::move(args), std::vector<Utils::Text::utf8>(environment))
	{
	}
}
}
}

#endif
