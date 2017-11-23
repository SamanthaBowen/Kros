#ifndef Unicorn_Core_Symbolic_detail_LocalFunctionImpl_hpp
#define Unicorn_Core_Symbolic_detail_LocalFunctionImpl_hpp

#include "FunctionImpl.hpp"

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
			public:
				virtual ~LocalFunctionImpl() = default;

				virtual SymbolicObject operator()(SymbolicObject &&argument) override;
			private:
				std::function<SymbolicObject(SymbolicObject &&)> mFunction;

				template <typename F>
				inline LocalFunctionImpl(std::shared_ptr<Runtime> &&runtime, F f) :
					FunctionImpl(std::move(runtime)),
					mFunction(std::move(f))
				{
				}
		};
	}
}
}
}

#endif
