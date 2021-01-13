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
		class RemoteProcedureImpl final :
			public ProcedureImpl
		{
			public:
				virtual ~RemoteProcedureImpl() = default;

				virtual SymbolicObject operator()() override final;
			private:
				inline RemoteProcedureImpl(std::shared_ptr<Runtime> &&runtime) :
					ProcedureImpl(std::move(runtime))
				{
				}
		};
	}
}
}
}

#endif
