#ifndef Unicorn_Aux_Media_DefaultPoolStrategy_hpp
#define Unicorn_Aux_Media_DefaultPoolStrategy_hpp

#include "PoolStrategy.hpp"

namespace Unicorn::Aux::Media
{
	class DefaultPoolStrategy :
		public PoolStrategy
	{
		public:
			virtual ~DefaultPoolStrategy() = default;

			virtual std::unique_ptr<PoolBase> Allocate(const Utils::poly_flyweight<MessageFormat> &format) override final;
			virtual void Free(std::unique_ptr<PoolBase> &&pool) override final;
	};
}

#endif
