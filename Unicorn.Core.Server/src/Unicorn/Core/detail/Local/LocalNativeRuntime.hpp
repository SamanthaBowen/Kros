#ifndef Unicorn_Core_detail_Local_LocalNativeRuntime_hpp
#define Unicorn_Core_detail_Local_LocalNativeRuntime_hpp

#include <config.hpp>

#include "Unicorn/Core/Runtime.hpp"

namespace Unicorn
{
namespace Core
{
	class System;

	namespace detail
	{
	namespace Local
	{
		class LocalNativeRuntime :
			public Runtime
		{
			friend class Core::System;

			private:
				LocalNativeRuntime() = default;
				virtual void HandleStart() override final;
				virtual void HandleStop() override final;
		};
	}
	}
}
}

#endif
