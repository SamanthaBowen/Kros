#ifndef Kros_Core_Runtimes_Runtime_hpp
#define Kros_Core_Runtimes_Runtime_hpp

#include <future>
#include <Kros/Core/Runtimes/RuntimeState.hpp>
#include <Kros/Core/Symbolic/Symbol.hpp>
#include <Kros/Core/Symbolic/Opaques/Opaque.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueClass.hpp>

#include "StopReason.hpp"

namespace Kros::Core
{
	class AppInstance;

	class Runtime :
		public Opaque
	{
		public:
			using direct_bases = std::tuple<Opaque>;

			static Symbol symbol();
			static OpaqueClass symbolic_type();

			virtual ~Runtime() = default;

			std::shared_ptr<AppInstance> GetAppInstance();

			virtual RuntimeState GetState() const = 0;
			virtual std::shared_future<StopReason> GetStopReason() const = 0;

			virtual void Resume() = 0;
			virtual void ForcePause() = 0;
			virtual void ForceStop() = 0;
		protected:
			Runtime();
		private:
			std::shared_ptr<AppInstance> mAppInstance;
	};
}

#include "Kros/Core/Applications/AppInstance.hpp"

#endif
