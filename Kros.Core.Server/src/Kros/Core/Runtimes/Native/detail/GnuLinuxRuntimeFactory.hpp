#ifndef Kros_Core_Runtimes_Native_detail_GnuLinuxRuntimeFactory_hpp
#define Kros_Core_Runtimes_Native_detail_GnuLinuxRuntimeFactory_hpp

#include "Kros/Core/Runtimes/RuntimeFactory.hpp"

namespace Kros::Core::Native::detail
{
	class GnuLinuxRuntimeManager;

	class GnuLinuxRuntimeFactory :
		public RuntimeFactory
	{
		public:
			GnuLinuxRuntimeFactory();
			~GnuLinuxRuntimeFactory();
		private:
			std::shared_ptr<GnuLinuxRuntimeManager> mManager;

			virtual std::shared_ptr<Runtime> CreateRuntimeImpl(const RuntimeSetup& obj) override;
	};
}

#endif
