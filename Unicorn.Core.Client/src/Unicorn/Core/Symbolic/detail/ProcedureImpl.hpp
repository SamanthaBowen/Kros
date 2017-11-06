#ifndef Unicorn_Core_Symbolic_detail_ProcedureImpl_hpp
#define Unicorn_Core_Symbolic_detail_ProcedureImpl_hpp

#include <Unicorn/Core/Symbolic/detail/UniqueImpl.hpp>

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace detail
{
	class ProcedureImpl :
		public UniqueImpl
	{
		private:
			inline ProcedureImpl(uint64_t index) :
				UniqueImpl(index)
			{
			}
	};
}
}
}
}

#endif
