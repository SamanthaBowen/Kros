#ifndef Unicorn_Core_Symbolic_detail_UniqueImpl_hpp
#define Unicorn_Core_Symbolic_detail_UniqueImpl_hpp

#include <memory>

#include "Unicorn/Core/Runtime.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace detail
{
	class UniqueImpl
	{
		public:
			~UniqueImpl();
		protected:
			UniqueImpl(std::shared_ptr<Runtime> &&runtime, uint32_t halfIndex);
		private:
			std::shared_ptr<Runtime> mRuntime;
			uint32_t mHalfIndex;
	};
}
}
}
}

#endif
