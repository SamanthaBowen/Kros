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
		class LocalRuntime;
	}
	}

	class System :
		public Session
	{

		friend class Core::Context;

		public:
			static std::shared_ptr<System> GetCurrent();
			static std::shared_ptr<detail::Local::LocalRuntime> GetCurrentSystemLocalRuntime();

			virtual ~System() = default;

			virtual std::shared_ptr<System> GetSystem() override final;
		private:
			std::shared_ptr<detail::Local::LocalRuntime> mLocalRuntime;

			System(const std::shared_ptr<detail::Local::LocalRuntime> &localRuntime);
	};
}
}

#include "detail/Local/LocalRuntime.hpp"

#endif
