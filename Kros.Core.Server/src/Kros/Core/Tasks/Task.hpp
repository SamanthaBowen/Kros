// HACK: Have outside of include guard to get around include order nonsense.
#include <Kros/Core/Contexts/Context.hpp>

#ifndef Kros_Core_Tasks_Task_hpp
#define Kros_Core_Tasks_Task_hpp

#include <chrono>
#include <Kros/Core/Symbolic/Opaques/OpaqueClass.hpp>

#include "Intent.hpp"
#include "TaskClass.hpp"

namespace Kros::Core
{
	class Task :
		public Context
	{
		public:
			using direct_bases = std::tuple<Context>;

			static Symbol symbol();
			static OpaqueClass symbolic_type();

			// TODO: TaskClass GetClass() const;
			// TODO: std::shared_ptr<Agent> GetAgent() const;
			Intent GetIntent() const;

			virtual std::shared_ptr<Runtime> GetRuntime() override final;
			virtual std::shared_ptr<AppInstance> GetAppInstance() override final;
			virtual std::shared_ptr<Domain> GetDomain() override final;
			virtual std::shared_ptr<Task> GetTask() override final;
		private:
			// TODO: std::shared_ptr<Agent> mAgent;
			std::chrono::steady_clock::time_point mTimeLaunched;

			virtual Intent GetIntentImpl() const = 0;

			inline virtual Context* GetContinuation() override final { return this; }
	};
};

#endif
