#ifndef Kros_Core_Runtimes_Runtime_hpp
#define Kros_Core_Runtimes_Runtime_hpp

#include <future>
#include <Kros/Core/Runtimes/RuntimeState.hpp>

#include "Kros/Core/Context.hpp"
#include "Kros/Core/Applications/AppInstance.hpp"

#include "StopReason.hpp"

namespace Kros::Core
{
	class Runtime :
		public Context
	{
		public:
			virtual ~Runtime() = default;

			virtual std::shared_ptr<AppInstance> GetAppInstance() override final;
			virtual std::shared_ptr<Domain> GetDomain() override final;

			virtual RuntimeState GetState() const = 0;
			virtual std::shared_future<StopReason> GetStopReason() const = 0;

			virtual void Resume() = 0;
			virtual void ForcePause() = 0;
			virtual void ForceStop() = 0;
		protected:
			Runtime();
	};
}

#endif
