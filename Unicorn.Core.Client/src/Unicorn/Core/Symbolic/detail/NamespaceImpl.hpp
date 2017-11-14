#ifndef Unicorn_Core_Symbolic_detail_NamespaceImpl_hpp
#define Unicorn_Core_Symbolic_detail_NamespaceImpl_hpp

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
		class NamespaceImpl :
			public UniqueImpl
		{
			friend class Core::detail::RemoteObjectManager;

			private:
				inline NamespaceImpl(RemoteReference reference) :
					UniqueImpl(reference)
				{
				}
		};
	}
	}
}
}

#endif
