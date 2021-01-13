#ifndef Kros_Core_Symbolic_detail_RemoteFunctionImpl_hpp
#define Kros_Core_Symbolic_detail_RemoteFunctionImpl_hpp

#include "FunctionImpl.hpp"

namespace Kros
{
namespace Core
{
namespace Symbolic
{
	namespace detail
	{
		class RemoteFunctionImpl final :
			public FunctionImpl
		{
			public:
				virtual ~RemoteFunctionImpl() = default;

				virtual SymbolicObject operator()(SymbolicObject &&argument) override;
			private:
				inline RemoteFunctionImpl(std::shared_ptr<Runtime> &&runtime) :
					FunctionImpl(std::move(runtime))
				{
				}
		};
	}
}
}
}

#endif
