#ifndef Kros_Core_Runtimes_Native_detail_SystemSocket_hpp
#define Kros_Core_Runtimes_Native_detail_SystemSocket_hpp

#include <memory>

namespace Kros::Core::Native::detail
{
	class SystemSocket
	{
		public:
			static std::shared_ptr<SystemSocket> GetInstance();

			~SystemSocket();

			int GetPosixFileDescriptor();
		private:
			struct Impl;

			std::unique_ptr<Impl> mImpl;

			SystemSocket();
	};
}

#endif
