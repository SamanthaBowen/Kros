#ifndef Unicorn_Core_Symbolic_detail_FunctionImpl_hpp
#define Unicorn_Core_Symbolic_detail_FunctionImpl_hpp

#include <Unicorn/Core/Symbolic/detail/UniqueImpl.hpp>

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace detail
{
	class FunctionImpl :
		public UniqueImpl
	{
		private:
			inline FunctionImpl(std::shared_ptr<Runtime> &&runtime, RemoteReference remoteReference) :
				UniqueImpl(std::move(runtime), remoteReference)
			{
			}
	};
}
}
}
}

#endif
