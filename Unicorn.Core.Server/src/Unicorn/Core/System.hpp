#ifndef Unicorn_Core_System_hpp
#define Unicorn_Core_System_hpp

#include <Unicorn/Core/Domain.hpp>
#include <memory>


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
		public Domain
	{
		public:
			static std::shared_ptr<System> GetCurrent();
		private:
			static detail::Local::LocalNativeRuntime gSystemRuntime;
			static std::shared_ptr<detail::Local::LocalNativeRuntime> gSystemRuntimePtr;
			static System gSystem;
			static std::shared_ptr<System> gSystemPtr;

			System();
	};

	inline std::shared_ptr<System> System::GetCurrent()
	{
		return gSystemPtr;
	}
}
}

#endif
