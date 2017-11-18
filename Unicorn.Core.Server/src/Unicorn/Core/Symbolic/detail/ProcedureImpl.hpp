#ifndef Unicorn_Core_Symbolic_detail_ProcedureImpl_hpp
#define Unicorn_Core_Symbolic_detail_ProcedureImpl_hpp

#include "UniqueImpl.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
	class SymbolicObject;

	namespace detail
	{
		class ProcedureImpl :
			public UniqueImpl, public std::enable_shared_from_this<ProcedureImpl>
		{
			public:
				SymbolicObject operator()();
			private:
				inline ProcedureImpl(std::shared_ptr<Runtime> &&runtime) :
					UniqueImpl(std::move(runtime))
				{
				}
		};
	}
}
}
}

#endif
