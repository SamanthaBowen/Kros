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
			static std::shared_ptr<System> GetCurrent();

			virtual ~System() = default;

			virtual std::shared_ptr<System> GetSystem() override final;
		private:
			static std::shared_ptr<detail::Local::LocalNativeRuntime> GetCurrentSystemLocalRuntime();

			System();
	};
}
}

#endif
