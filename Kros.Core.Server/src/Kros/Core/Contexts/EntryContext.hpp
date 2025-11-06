#ifndef Kros_Core_Contexts_EntryContext_hpp
#define Kros_Core_Contexts_EntryContext_hpp

#include "Context.hpp"

namespace Kros::Core
{
	class Runtime;

	class EntryContext :
		public Context
	{
		public:
			using direct_bases = std::tuple<Context>;

			// TODO: static Symbol symbol();
			// TODO: static OpaqueClass symbolic_type();

			EntryContext(std::shared_ptr<Runtime> runtime);

			virtual std::shared_ptr<Runtime> GetRuntime() override final;
			virtual std::shared_ptr<AppInstance> GetAppInstance() override final;
			virtual std::shared_ptr<Domain> GetDomain() override final;
			virtual std::shared_ptr<Task> GetTask() override final;
		private:
			std::shared_ptr<Runtime> mRuntime;

			inline virtual Context* GetContinuation() override final { return this; }
	};
};

#include "Kros/Core/Runtimes/Runtime.hpp"

#endif
