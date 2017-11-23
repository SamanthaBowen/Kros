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
	class Procedure;

	namespace detail
	{
		class ProcedureImpl :
			public UniqueImpl, public std::enable_shared_from_this<ProcedureImpl>
		{
			public:
				virtual ~ProcedureImpl() = default;

				virtual SymbolicObject operator()() = 0;
			protected:
				inline ProcedureImpl(std::shared_ptr<Runtime> &&runtime) :
					UniqueImpl(std::move(runtime))
				{
				}

				Procedure AsProcedure();
		};
	}
}
}
}

#endif
