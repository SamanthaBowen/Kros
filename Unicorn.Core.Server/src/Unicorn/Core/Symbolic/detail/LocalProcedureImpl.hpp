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
	class Procedure;

	namespace detail
	{
		class LocalProcedureImpl final :
			public ProcedureImpl
		{
			friend class Symbolic::Procedure;

			public:
				template <typename F>
				LocalProcedureImpl(F &&f);

				virtual ~LocalProcedureImpl() = default;

				virtual SymbolicObject operator()() override final;
			private:
				std::function<SymbolicObject()> mProcedure;
		};

		template <typename F>
		inline LocalProcedureImpl::LocalProcedureImpl(F &&f) :
			ProcedureImpl(System::GetCurrentSystemLocalRuntime()),
			mProcedure(std::forward<F>(f))
		{
		}
	}
}
}
}

#endif
