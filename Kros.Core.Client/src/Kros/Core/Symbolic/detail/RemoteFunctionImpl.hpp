#ifndef Kros_Core_Symbolic_detail_RemoteFunctionImpl_hpp
#define Kros_Core_Symbolic_detail_RemoteFunctionImpl_hpp

#include "FunctionImpl.hpp"

namespace Kros
{
namespace Core
{
namespace Symbolic
{
namespace detail
{
	class RemoteFunctionImpl :
		public FunctionImpl
	{
		friend class Core::detail::RemoteObjectManager;

		public:
			virtual SymbolicObject operator()(SymbolicObject &&argument) override;
		private:
			inline RemoteFunctionImpl(RemoteReference reference) :
				FunctionImpl(reference)
			{
			}
	};
}
}
}
}

#endif
