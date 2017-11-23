#ifndef Unicorn_Core_Symbolic_detail_ProcedureImpl_hpp
#define Unicorn_Core_Symbolic_detail_ProcedureImpl_hpp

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
		class ProcedureImpl :
			public UniqueImpl
		{
			friend class Core::detail::RemoteObjectManager;

			protected:
				inline ProcedureImpl(RemoteReference reference) :
					UniqueImpl(reference)
				{
				}
		};
	}
	}
}
}

#endif
