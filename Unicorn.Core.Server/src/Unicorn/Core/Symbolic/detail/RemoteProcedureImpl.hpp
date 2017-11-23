#ifndef Unicorn_Core_Symbolic_detail_RemoteProcedureImpl_hpp
#define Unicorn_Core_Symbolic_detail_RemoteProcedureImpl_hpp

#include "ProcedureImpl.hpp"

namespace Unicorn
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
