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
		class SymbolicObject;

		namespace detail
		{
			class FunctionImpl :
				public UniqueImpl, public std::enable_shared_from_this<FunctionImpl>
			{
				friend class Core::detail::RemoteObjectManager;

				public:
					SymbolicObject operator()(SymbolicObject &&argument);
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
