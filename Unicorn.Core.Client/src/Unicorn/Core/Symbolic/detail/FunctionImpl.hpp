#ifndef Unicorn_Core_Symbolic_detail_FunctionImpl_hpp
#define Unicorn_Core_Symbolic_detail_FunctionImpl_hpp

#include "UniqueImpl.hpp"

namespace Unicorn
{
namespace Core
{
	namespace detail
	{
		class RemoteObjectManager;
	}

	namespace Symbolic
	{
	namespace detail
	{
		class FunctionImpl :
			public UniqueImpl
		{
			friend class Core::detail::RemoteObjectManager;

			private:
				inline FunctionImpl(RemoteReference reference) :
					UniqueImpl(reference)
				{
				}
		};
	}
	}
}
}

#endif
