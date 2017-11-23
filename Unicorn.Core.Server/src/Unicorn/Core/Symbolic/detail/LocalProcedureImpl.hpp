#ifndef Unicorn_Core_Symbolic_detail_LocalProcedureImpl_hpp
#define Unicorn_Core_Symbolic_detail_LocalProcedureImpl_hpp

#include "ProcedureImpl.hpp"
#include "Unicorn/Core/System.hpp"
#include "Unicorn/Core/Symbolic/SymbolicObject.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
	namespace detail
	{
		class LocalProcedureImpl final :
			public ProcedureImpl
		{
			public:
				virtual ~LocalProcedureImpl() = default;

				virtual SymbolicObject operator()() override final;
			private:
				std::function<SymbolicObject()> mProcedure;

				template <typename F>
				inline LocalProcedureImpl(F f) :
					ProcedureImpl(System::GetCurrentSystemLocalRuntime()),
					mProcedure(std::move(f))
				{
				}
		};
	}
}
}
}

#endif
