#ifndef Unicorn_Core_System_hpp
#define Unicorn_Core_System_hpp

#include <memory>

#include "Session.hpp"

namespace Unicorn
{
namespace Core
{
	namespace detail
	{
	namespace Local
	{
		class LocalNativeRuntime;
	}
	}

	class System :
		public Session
	{
		friend class Core::Context;

		public:
			virtual ~System() = default;

			static std::shared_ptr<System> GetCurrent();
		private:
			static detail::Local::LocalNativeRuntime gSystemRuntime;
			static std::shared_ptr<detail::Local::LocalNativeRuntime> gSystemRuntimePtr;
			static System gSystem;
			static std::shared_ptr<System> gSystemPtr;

			System();

			virtual std::shared_ptr<System> GetSystem() override final;
	};

	inline std::shared_ptr<System> System::GetCurrent()
	{
		return gSystemPtr;
	}
}
}

#endif
