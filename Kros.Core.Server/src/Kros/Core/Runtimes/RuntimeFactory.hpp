#ifndef Kros_Core_Runtimes_RuntimeFactory_hpp
#define Kros_Core_Runtimes_RuntimeFactory_hpp

#include <unordered_set>

#include "RuntimeFactoryInputType.hpp"

namespace Kros::Core
{
	class Runtime;

	class RuntimeFactory
	{
		public:
			const RuntimeFactoryInputType& GetSetupType() const;
			std::shared_ptr<Runtime> CreateRuntime(const RuntimeSetup& obj);
		protected:
			RuntimeFactory(RuntimeFactoryInputType setupType);
		private:
			RuntimeFactoryInputType mSetupType;

			virtual std::shared_ptr<Runtime> CreateRuntimeImpl(const RuntimeSetup& obj) = 0;
	};

	inline const RuntimeFactoryInputType& RuntimeFactory::GetSetupType() const
	{
		return mSetupType;
	}
}

#include "Runtime.hpp"

#endif
