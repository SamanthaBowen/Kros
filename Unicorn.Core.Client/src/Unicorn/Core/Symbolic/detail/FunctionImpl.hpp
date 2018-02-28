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
			class LocalFunctionImpl;
			class RemoteFunctionImpl;

			class FunctionImpl :
				public UniqueImpl, public std::enable_shared_from_this<FunctionImpl>
			{
				friend class detail::LocalFunctionImpl;
				friend class detail::RemoteFunctionImpl;
				friend class Core::detail::RemoteObjectManager;

				public:
					virtual SymbolicObject operator()(SymbolicObject &&argument) = 0;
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
