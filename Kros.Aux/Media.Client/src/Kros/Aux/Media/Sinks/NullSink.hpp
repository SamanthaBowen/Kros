#ifndef Kros_Aux_Media_Sinks_NullSink_hpp
#define Kros_Aux_Media_Sinks_NullSink_hpp

#include "Kros/Aux/Media/Sink.hpp"

namespace Kros::Aux::Media::Sinks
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
