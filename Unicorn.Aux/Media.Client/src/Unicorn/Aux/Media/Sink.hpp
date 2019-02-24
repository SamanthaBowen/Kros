#ifndef Unicorn_Aux_Media_Sink_hpp
#define Unicorn_Aux_Media_Sink_hpp

#include "Node.hpp"
#include "InStream.hpp"
#include "OutStream.hpp"
#include "PoolStrategy.hpp"

namespace Unicorn::Aux::Media
{
	class Sink :
		public virtual Node
	{
		public:
			virtual ~Sink() = default;

			void AddInput(std::unique_ptr<InStream> &&input);
			std::unique_ptr<OutStream> OpenWrite();
			std::unique_ptr<OutStream> OpenWrite(std::unique_ptr<PoolStrategy> &&poolStrategy);
		private:
			virtual void HandleOpenWrite(std::unique_ptr<InStream> stream) = 0;
	};
}

#endif
