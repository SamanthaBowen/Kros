#ifndef Unicorn_Aux_Media_PoolStrategy_hpp
#define Unicorn_Aux_Media_PoolStrategy_hpp

#include <memory>
#include <Unicorn/Utils/Poly/poly_flyweight.hpp>

namespace Unicorn::Aux::Media
{
	class PoolBase;
	class MessageFormat;

	class PoolStrategy
	{
		public:
			virtual ~PoolStrategy() = default;

			virtual std::unique_ptr<PoolBase> Allocate(const Utils::poly_flyweight<MessageFormat> &format) = 0;
			virtual void Free(std::unique_ptr<PoolBase> &&pool) = 0;
	};
}

#include "Pool.hpp"

#endif
