#ifndef Kros_Core_Symbolic_detail_FunctionImpl_hpp
#define Kros_Core_Symbolic_detail_FunctionImpl_hpp

#include "UniqueImpl.hpp"

namespace Kros
{
namespace Core
{
namespace Symbolic
{
	class SymbolicObject;
	class Function;

	namespace detail
	{
		class FunctionImpl :
			public UniqueImpl, public std::enable_shared_from_this<FunctionImpl>
		{
			public:
				virtual ~FunctionImpl() = default;

				virtual SymbolicObject operator()(SymbolicObject &&argument) = 0;
			protected:
				inline FunctionImpl(std::shared_ptr<Runtime> &&runtime) :
					UniqueImpl(std::move(runtime))
				{
				}

				Function AsFunction();
		};
	}
}
}
}

#endif
