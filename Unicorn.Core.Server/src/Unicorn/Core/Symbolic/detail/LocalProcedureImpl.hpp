#ifndef Unicorn_Core_Symbolic_detail_LocalProcedureImpl_hpp
#define Unicorn_Core_Symbolic_detail_LocalProcedureImpl_hpp

#include "ProcedureImpl.hpp"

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

				template <typename T>
				inline LocalProcedureImpl(std::shared_ptr<Runtime> &&runtime, F f) :
					ProcedureImpl(std::move(runtime)),
					mProcedure(std::move(f))
				{
				}
		};
	}
}
}
}

#endif
