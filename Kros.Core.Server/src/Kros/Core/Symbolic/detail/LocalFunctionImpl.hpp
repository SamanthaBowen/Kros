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
	class Function;

	namespace detail
	{
		class LocalFunctionImpl final :
			public FunctionImpl
		{
			friend class Core::Context;
			friend class Symbolic::Function;

			public:
				template <typename F>
				LocalFunctionImpl(F &&f);

				virtual ~LocalFunctionImpl() = default;

				virtual SymbolicObject operator()(SymbolicObject &&argument) override;
			private:
				std::function<SymbolicObject(SymbolicObject &&)> mFunction;
		};

		template <typename F>
		inline LocalFunctionImpl::LocalFunctionImpl(F &&f) :
			FunctionImpl(System::GetCurrentSystemLocalRuntime()),
			mFunction(std::forward<F>(f))
		{
		}
	}
}
}
}

#endif
