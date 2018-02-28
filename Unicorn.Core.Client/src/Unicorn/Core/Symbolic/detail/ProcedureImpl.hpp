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
		class SymbolicObject;

		namespace detail
		{
			class LocalProcedureImpl;
			class RemoteProcedureImpl;

			class ProcedureImpl :
				public UniqueImpl, public std::enable_shared_from_this<ProcedureImpl>
			{
				friend class detail::LocalProcedureImpl;
				friend class detail::RemoteProcedureImpl;
				friend class Core::detail::RemoteObjectManager;

				public:
					virtual SymbolicObject operator()() = 0;
				private:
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
