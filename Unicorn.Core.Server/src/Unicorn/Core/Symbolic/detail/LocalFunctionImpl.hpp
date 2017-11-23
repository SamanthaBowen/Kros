#ifndef Unicorn_Core_Symbolic_detail_LocalFunctionImpl_hpp
#define Unicorn_Core_Symbolic_detail_LocalFunctionImpl_hpp

#include "FunctionImpl.hpp"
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
		class LocalFunctionImpl final :
			public FunctionImpl
		{
			friend class Core::Context;

			public:
				virtual ~LocalFunctionImpl() = default;

				virtual SymbolicObject operator()(SymbolicObject &&argument) override;
			private:
				std::function<SymbolicObject(SymbolicObject &&)> mFunction;

				template <typename F>
				inline LocalFunctionImpl(F f) :
					FunctionImpl(System::GetCurrentSystemLocalRuntime()),
					mFunction(std::move(f))
				{
				}
		};
	}
}
}
}

#endif
