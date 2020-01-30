#ifndef Unicorn_Aux_Media_Sinks_NullSink_hpp
#define Unicorn_Aux_Media_Sinks_NullSink_hpp

#include "Unicorn/Aux/Media/Sink.hpp"

namespace Unicorn::Aux::Media::Sinks
{
	class NullSink :
		public Node
	{
		private:
			virtual void HandleOpenWrite(std::unique_ptr<InStream> stream) = 0;
	};

	inline void NullSink::HandleOpenWrite(std::unique_ptr<InStream> stream)
	{
		stream->SetConsumerForAll([](auto &&) {});
	}
}

#endif
