#ifndef Kros_Core_Applications_detail_AppInstanceInitializationContext_hpp
#define Kros_Core_Applications_detail_AppInstanceInitializationContext_hpp

#include "Kros/Core/Contexts/Context.hpp"

namespace Kros::Core::detail
{
	class AppInstanceInitializationContext :
		public Context
	{
		public:
			using direct_bases = std::tuple<Context>;

			// TODO: static Symbol symbol();
			// TODO: static OpaqueClass symbolic_type();

			AppInstanceInitializationContext(std::shared_ptr<AppInstance> appInstance);

			virtual std::shared_ptr<Runtime> GetRuntime() override final;
			virtual std::shared_ptr<AppInstance> GetAppInstance() override final;
			virtual std::shared_ptr<Domain> GetDomain() override final;
			virtual std::shared_ptr<Task> GetTask() override final;
		private:
			std::shared_ptr<AppInstance> mAppInstance;

			inline virtual Context* GetContinuation() override final { return this; }
	};
};

#endif
