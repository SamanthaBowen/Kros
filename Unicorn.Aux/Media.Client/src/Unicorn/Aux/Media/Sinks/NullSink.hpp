#ifndef Unicorn_Aux_Media_Sinks_NullSink_hpp
#define Unicorn_Aux_Media_Sinks_NullSink_hpp

#include "Unicorn/Aux/Media/Sink.hpp"

namespace Unicorn::Aux::Media::Sinks
{
	//! \brief A Sink that discards all received Messages.
	class NullSink final :
		public Sink
	{
		private:
			virtual void HandleOpenWrite(std::unique_ptr<InStream> stream) override final;
	};

	inline void NullSink::HandleOpenWrite(std::unique_ptr<InStream> stream)
	{
		stream->SetConsumerForAll([](auto &&) {});
	}
}

#endif
