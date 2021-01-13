#ifndef Kros_Core_Symbolic_detail_RemoteProcedureImpl_hpp
#define Kros_Core_Symbolic_detail_RemoteProcedureImpl_hpp

#include "ProcedureImpl.hpp"

namespace Kros
{
namespace Core
{
namespace Symbolic
{
namespace detail
{
	class RemoteProcedureImpl :
		public ProcedureImpl
	{
		friend class Core::detail::RemoteObjectManager;

		public:
			virtual SymbolicObject operator()() override;
		private:
			inline RemoteProcedureImpl(RemoteReference reference) :
				ProcedureImpl(reference)
			{
			}
	};
}
}
}
}

#endif
