#ifndef Kros_Core_Runtimes_Native_detail_SystemSocket_hpp
#define Kros_Core_Runtimes_Native_detail_SystemSocket_hpp

#include <memory>

namespace Kros::Core::Native::detail
{
	class GnuLinuxRuntimeManager;

	class SystemSocket
	{
		friend GnuLinuxRuntimeManager;

		public:
			~SystemSocket();

			int GetPosixFileDescriptor();
		private:
			struct Impl;

			std::unique_ptr<Impl> mImpl;

			SystemSocket(GnuLinuxRuntimeManager* manager);
	};
}

#endif
