#ifndef Unicorn_Aux_Media_Source_hpp
#define Unicorn_Aux_Media_Source_hpp

#include "Node.hpp"
#include "InStream.hpp"
#include "OutStream.hpp"
#include "PoolStrategy.hpp"

namespace Unicorn::Aux::Media
{
	class Source :
		public virtual Node
	{
		public:
			virtual ~Source() = default;

			std::unique_ptr<InStream> OpenRead();
			std::unique_ptr<InStream> OpenRead(std::unique_ptr<PoolStrategy> &&poolStrategy);
		private:
			virtual void HandleOpenRead(std::unique_ptr<OutStream> stream) = 0;
	};
}

#endif
